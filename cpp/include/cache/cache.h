#ifndef CACHE_H
#define CACHE_H

#include <unordered_map>
#include <string>
#include <cstddef>
#include <queue>

class Cache
{
private:
    std::unordered_map<std::string, int> storage;
    size_t capacity;
    std::queue<std::string> insertionOrder;

public:
    // Constructor
    Cache(size_t cap)
    {
        capacity = cap;
    }

    // Insert or update an entry
    void put(std::string key, int value)
    {
        // Handle zero capacity
        if (capacity == 0)
        {
            return;
        }

        // Update existing key
        if (storage.find(key) != storage.end())
        {
            storage[key] = value;
            return;
        }

        // FIFO eviction
        if (storage.size() >= capacity)
        {
            std::string oldestKey = insertionOrder.front();

            insertionOrder.pop();
            storage.erase(oldestKey);
        }

        // Insert new entry
        storage[key] = value;
        insertionOrder.push(key);
    }

    // Retrieve an entry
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