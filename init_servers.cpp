#include "include/init_servers.h"

void initServers(LoadBalancer &lb)
{
    lb.addServer(new Server(1, "US-East", 100, 37.4, -78.6, 12.0, 3.5, 32, 128, 2000));
    lb.addServer(new Server(2, "EU-West", 150, 53.3, -6.2, 8.0, 4.5, 48, 256, 4000));
    lb.addServer(new Server(3, "APAC-SE", 80, 1.3, 103.8, 25.0, 2.5, 16, 64, 1000));
    lb.addServer(new Server(4, "IN-South", 90, 19.0, 72.8, 20.0, 2.3, 16, 64, 1000));
    lb.addServer(new Server(5, "EU-Cent", 120, 50.1, 8.6, 10.0, 3.2, 32, 128, 2000));
}
