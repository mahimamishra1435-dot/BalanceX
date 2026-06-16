#pragma once

#include <string>

class Server
{
public:
    int id;
    std::string name;
    int capacity;
    int currentLoad;
    double lat;
    double lon;

    double latency;
    double weight;
    bool isActive;

    int cpuCores;
    double ramGB;
    double storageGB;

    Server(int id,
           const std::string &name,
           int cap,
           double lat,
           double lon,
           double latency,
           double weight,
           int cores,
           double ram,
           double storage);

    double loadFactor() const;
    double effectiveLatency() const;
    double weightedScore() const;
    double usedRAM() const;
};
