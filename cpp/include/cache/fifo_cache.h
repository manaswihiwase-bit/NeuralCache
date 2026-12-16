#ifndef FIFO_CACHE_H
#define FIFO_CACHE_H

#include <unordered_map>
#include <list>
#include <string>
#include <cstddef>

class FIFOCache
{
private:
    size_t capacity;

    std::unordered_map<std::string, int> storage;

    std::list<std::string> insertionOrder;

    std::unordered_map<std::string, std::list<std::string>::iterator> positions;

public:

    FIFOCache(size_t cap)
        : capacity(cap)
    {
    }

    int get(const std::string& key)
    {
        auto it = storage.find(key);

        if (it == storage.end())
        {
            return -1;
        }

        return it->second;
    }

    void put(const std::string& key, int value)
    {
        if (capacity == 0)
        {
            return;
        }

        auto it = storage.find(key);

        if (it != storage.end())
        {
            storage[key] = value;
            return;
        }

        if (storage.size() == capacity)
        {
            std::string oldestKey = insertionOrder.front();

            insertionOrder.pop_front();

            storage.erase(oldestKey);
            positions.erase(oldestKey);
        }

        insertionOrder.push_back(key);

        positions[key] = std::prev(insertionOrder.end());

        storage[key] = value;
    }
};

#endif