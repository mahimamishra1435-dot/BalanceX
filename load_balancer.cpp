#include "include/load_balancer.h"

using namespace std;

static void heapify(vector<Server *> &heap, int n, int i, bool (*cmp)(Server *, Server *))
{
    int min = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;
    if (l < n && cmp(heap[l], heap[min]))
        min = l;
    if (r < n && cmp(heap[r], heap[min]))
        min = r;
    if (min != i)
    {
        Server *temp = heap[min];
        heap[min] = heap[i];
        heap[i] = temp;
        heapify(heap, n, min, cmp);
    }
}

static void buildMinHeap(vector<Server *> &heap, bool (*cmp)(Server *, Server *))
{
    int n = (int)heap.size();
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(heap, n, i, cmp);
}

LoadBalancer::LoadBalancer() {}

void LoadBalancer::addServer(Server *s)
{
    serverMap_[s->id] = s;
}

Server *LoadBalancer::leastConnections()
{
    vector<Server *> heap;
    for (auto &p : serverMap_)
        if (p.second->isActive)
            heap.push_back(p.second);

    if (heap.empty())
        return nullptr;

    buildMinHeap(heap, [](Server *a, Server *b)
                 { return a->loadFactor() < b->loadFactor(); });
    Server *best = heap[0];
    best->currentLoad++;
    return best;
}

Server *LoadBalancer::leastResponseTime()
{
    vector<Server *> heap;
    for (auto &p : serverMap_)
        if (p.second->isActive)
            heap.push_back(p.second);

    if (heap.empty())
        return nullptr;

    buildMinHeap(heap, [](Server *a, Server *b)
                 { return a->effectiveLatency() < b->effectiveLatency(); });
    Server *best = heap[0];
    best->currentLoad++;
    return best;
}

Server *LoadBalancer::weightedGreedy(double requestSizeGB)
{
    Server *best = nullptr;
    double bestScore = -1.0;

    for (auto &p : serverMap_)
    {
        Server *s = p.second;
        if (!s->isActive)
            continue;
        double freeStorage = s->storageGB * (1.0 - s->loadFactor());
        if (freeStorage < requestSizeGB)
            continue;
        double score = (freeStorage / s->storageGB) * s->weight;
        if (score > bestScore)
        {
            bestScore = score;
            best = s;
        }
    }

    if (best)
        best->currentLoad++;

    return best;
}

vector<Server *> LoadBalancer::getAllServers()
{
    vector<Server *> result;
    result.reserve(serverMap_.size());
    for (auto &p : serverMap_)
        result.push_back(p.second);
    return result;
}

void LoadBalancer::healthToggle(int id)
{
    auto it = serverMap_.find(id);
    if (it == serverMap_.end())
        return;

    Server *s = it->second;
    s->isActive = !s->isActive;
    if (!s->isActive)
        s->currentLoad = 0;
}

void LoadBalancer::resetLoads()
{
    for (auto &p : serverMap_)
        p.second->currentLoad = 0;
}
