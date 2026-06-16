#include "include/routes.h"

#include <iostream>

using namespace std;
using namespace crow;

static void addCORSHeaders(response &resp)
{
    resp.add_header("Access-Control-Allow-Origin", "*");
    resp.add_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
    resp.add_header("Access-Control-Allow-Headers", "Content-Type");
}

void registerRoutes(App<CORSHandler> &app, LoadBalancer &lb)
{
    using wvalue = json::wvalue;

    CROW_ROUTE(app, "/servers")([&]()
                                {
        auto servers = lb.getAllServers();
        wvalue res;
        int i = 0;
        for (auto s : servers)
        {
            res[i]["id"] = s->id;
            res[i]["name"] = s->name;
            res[i]["capacity"] = s->capacity;
            res[i]["currentLoad"] = s->currentLoad;
            res[i]["latency"] = s->latency;
            res[i]["effLatency"] = s->effectiveLatency();
            res[i]["weight"] = s->weight;
            res[i]["loadFactor"] = s->loadFactor();
            res[i]["status"] = s->isActive ? "active" : "down";
            res[i]["lat"] = s->lat;
            res[i]["lon"] = s->lon;
            res[i]["cpuCores"] = s->cpuCores;
            res[i]["ramGB"] = s->ramGB;
            res[i]["usedRAM"] = s->usedRAM();
            res[i]["storageGB"] = s->storageGB;
            i++;
        }
        response resp(res);
        addCORSHeaders(resp);
        return resp; });

    CROW_ROUTE(app, "/request/least").methods("POST"_method)([&](const request &req)
                                                             {
        ::Server *s = lb.leastConnections();
        if (s)
            cout << req.remote_ip_address << " redirected to " << s->name << "\n";
        else
            cout << req.remote_ip_address << " request dropped (no active server)\n";

        wvalue res;
        if (!s)
            res["message"] = "No active server";
        else
        {
            res["message"] = "Assigned (Least Connections)";
            res["server_id"] = s->id;
            res["server"] = s->name;
        }
        response resp(res);
        addCORSHeaders(resp);
        return resp; });

    CROW_ROUTE(app, "/request/latency").methods("POST"_method)([&](const request &req)
                                                               {
        ::Server *s = lb.leastResponseTime();
        if (s)
            cout << req.remote_ip_address << " redirected to " << s->name << "\n";
        else
            cout << req.remote_ip_address << " dropped (no active server)\n";

        wvalue res;
        if (!s)
            res["message"] = "No active server";
        else
        {
            res["message"] = "Assigned (Least Response Time)";
            res["server_id"] = s->id;
            res["server"] = s->name;
        }
        response resp(res);
        addCORSHeaders(resp);
        return resp; });

    CROW_ROUTE(app, "/request/weighted").methods("POST"_method)([&](const request &req)
                                                                {
        double requestSizeGB = 0.0;
        auto body = json::load(req.body);
        if (body && body.has("requestSizeGB"))
            requestSizeGB = body["requestSizeGB"].d();

        ::Server *s = lb.weightedGreedy(requestSizeGB);
        if (s)
            cout << req.remote_ip_address << " redirected to " << s->name << "\n";
        else
            cout << req.remote_ip_address << " dropped (no active server)\n";

        wvalue res;
        if (!s)
            res["message"] = "No active server";
        else
        {
            res["message"] = "Assigned (Weighted Greedy)";
            res["server_id"] = s->id;
            res["server"] = s->name;
            res["requestSizeGB"] = requestSizeGB;
            res["freeStorageGB"] = s->storageGB * (1.0 - s->loadFactor());
        }
        response resp(res);
        addCORSHeaders(resp);
        return resp; });

    CROW_ROUTE(app, "/toggle/<int>")([&](int id)
                                     {
        lb.healthToggle(id);
        wvalue res;
        res["message"] = "Server toggled";
        response resp(res);
        addCORSHeaders(resp);
        return resp; });

    CROW_ROUTE(app, "/reset")([&]
                              {
        lb.resetLoads();
        wvalue res;
        res["message"] = "All loads reset";
        response resp(res);
        addCORSHeaders(resp);
        return resp; });

    CROW_ROUTE(app, "/health")([]()
                               {
        wvalue res;
        res["status"] = "ok";
        response resp(res);
        addCORSHeaders(resp);
        return resp; });
}
