#pragma once

#include <mutex>
#include <unordered_map>
#include <vector>

#include "server.h"

class LoadBalancer
{
public:
    LoadBalancer();

    void addServer(Server *s);

    Server *leastConnections();
    Server *leastResponseTime();
    Server *weightedGreedy(double requestSizeGB);

    std::vector<Server *> getAllServers();
    void healthToggle(int id);
    void resetLoads();

private:
    std::mutex mtx_;
    std::unordered_map<int, Server *> serverMap_;
};
