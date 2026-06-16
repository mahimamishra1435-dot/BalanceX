#include "include/server.h"

using namespace std;

Server::Server(int id,
               const string &name,
               int cap,
               double lat,
               double lon,
               double latency,
               double weight,
               int cores,
               double ram,
               double storage)
    : id(id),
      name(name),
      capacity(cap),
      currentLoad(0),
      lat(lat),
      lon(lon),
      latency(latency),
      weight(weight),
      isActive(true),
      cpuCores(cores),
      ramGB(ram),
      storageGB(storage)
{
}

double Server::loadFactor() const
{
    return static_cast<double>(currentLoad) / capacity;
}

double Server::effectiveLatency() const
{
    return latency * (1.0 + loadFactor() * 3.0);
}

double Server::weightedScore() const
{
    return (1.0 - loadFactor()) * weight;
}

double Server::usedRAM() const
{
    return ramGB * loadFactor() * 0.1;
}
