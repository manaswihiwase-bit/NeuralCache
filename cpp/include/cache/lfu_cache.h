#ifndef LFU_CACHE_H
#define LFU_CACHE_H

#include <unordered_map>
#include <list>
#include <string>
#include <cstddef>

class LFUCache
{
private:
    std::unordered_map<std::string, int> values;
    std::unordered_map<std::string, int> frequencies;
    std::unordered_map<int, std::list<std::string>> frequencyKeys;

    std::unordered_map<std::string, std::list<std::string>::iterator> positions;

    size_t capacity;
    int minFrequency;

public:

    LFUCache(size_t cap)
        : capacity(cap), minFrequency(0)
    {
    }

    int get(const std::string& key)
    {
        if (values.find(key) == values.end())
        {
            return -1;
        }

        int freq = frequencies[key];

        frequencyKeys[freq].erase(positions[key]);

        frequencies[key]++;

        int newFreq = frequencies[key];

        frequencyKeys[newFreq].push_front(key);

        positions[key] = frequencyKeys[newFreq].begin();

        if (frequencyKeys[freq].empty() && minFrequency == freq)
        {
            minFrequency++;
        }

        return values[key];
    }

    void put(const std::string& key, int value)
    {
        if (capacity == 0)
        {
            return;
        }

        if (values.find(key) != values.end())
        {
            values[key] = value;
            get(key);
            return;
        }

        if (values.size() == capacity)
        {
            std::string keyToRemove = frequencyKeys[minFrequency].back();

            frequencyKeys[minFrequency].pop_back();

            values.erase(keyToRemove);
            frequencies.erase(keyToRemove);
            positions.erase(keyToRemove);
        }

        values[key] = value;
        frequencies[key] = 1;

        frequencyKeys[1].push_front(key);

        positions[key] = frequencyKeys[1].begin();

        minFrequency = 1;
    }
};

#endif