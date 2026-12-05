#ifndef CACHE_H
#define CACHE_H

#include <unordered_map>
#include <string>
#include <cstddef>

class Cache
{
private:
    std::unordered_map<std::string, int> storage;
    size_t capacity;

public:
    Cache(size_t cap)
    {
        capacity = cap;
    }

    void put(std::string key, int value)
    {
        storage[key] = value;
    }

    int get(std::string key)
    {
        if (storage.find(key) != storage.end())
        {
            return storage[key];
        }

        return -1;
    }
};

#endif