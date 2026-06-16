#define ASIO_STANDALONE
#define CROW_LOG_LEVEL 2

#include <iostream>
#include "crow.h"
#include "crow/middlewares/cors.h"
#include "include/init_servers.h"
#include "include/routes.h"

using namespace std;
using namespace crow;

int main()
{
    App<CORSHandler> app;

    LoadBalancer lb;
    initServers(lb);

    app.loglevel(LogLevel::Warning);

    auto &cors = app.get_middleware<CORSHandler>();
    cors.global()
        .headers("Content-Type", "application/json")
        .methods("POST"_method, "GET"_method, "OPTIONS"_method)
        .origin("*");

    registerRoutes(app, lb);

    cout << "Server started!" << endl;
    app.port(18080).multithreaded().run();
}
