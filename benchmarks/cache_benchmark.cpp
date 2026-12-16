#include <iostream>
#include <chrono>
#include <vector>
#include <string>

#include "cache/cache.h"
#include "cache/lfu_cache.h"
#include "cache/fifo_cache.h"


void benchmarkCache()
{
    Cache cache(100);

    int hits = 0;
    int misses = 0;

    std::vector<std::string> workload = {
    "A", "B", "C",
    "A", "B", "D",
    "A", "E", "B",
    "C", "A", "D",
    "B", "E", "A",
    "C", "B", "D"
};

    auto start = std::chrono::high_resolution_clock::now();

    for (const std::string& key : workload)
    {
        int result = cache.get(key);

        if (result == -1)
        {
            misses++;
            cache.put(key, 1);
        }
        else
        {
            hits++;
        }
    }

    auto end = std::chrono::high_resolution_clock::now();

    auto duration =
        std::chrono::duration_cast<std::chrono::microseconds>(
            end - start
        ).count();

    double hitRatio =
        (static_cast<double>(hits) / workload.size()) * 100;

    std::cout << "\n--- NeuralCache LRU Benchmark ---\n";

    std::cout << "Total Requests: " << workload.size() << "\n";
    std::cout << "Cache Hits: " << hits << "\n";
    std::cout << "Cache Misses: " << misses << "\n";
    std::cout << "Hit Ratio: " << hitRatio << "%\n";
    std::cout << "Execution Time: " << duration << " microseconds\n";
}


void benchmarkLFU()
{
    LFUCache cache(100);

    int hits = 0;
    int misses = 0;

   std::vector<std::string> workload = {
    "A", "B", "C",
    "A", "B", "D",
    "A", "E", "B",
    "C", "A", "D",
    "B", "E", "A",
    "C", "B", "D"
};

    auto start = std::chrono::high_resolution_clock::now();

    for (const std::string& key : workload)
    {
        int result = cache.get(key);

        if (result == -1)
        {
            misses++;
            cache.put(key, 1);
        }
        else
        {
            hits++;
        }
    }

    auto end = std::chrono::high_resolution_clock::now();

    auto duration =
        std::chrono::duration_cast<std::chrono::microseconds>(
            end - start
        ).count();

    double hitRatio =
        (static_cast<double>(hits) / workload.size()) * 100;

    std::cout << "\n--- NeuralCache LFU Benchmark ---\n";

    std::cout << "Total Requests: " << workload.size() << "\n";
    std::cout << "Cache Hits: " << hits << "\n";
    std::cout << "Cache Misses: " << misses << "\n";
    std::cout << "Hit Ratio: " << hitRatio << "%\n";
    std::cout << "Execution Time: " << duration << " microseconds\n";
}
void benchmarkFIFO()
{
    FIFOCache cache(3);

    int hits = 0;
    int misses = 0;

    std::vector<std::string> workload = {
        "A", "B", "C",
        "A", "B", "D",
        "A", "E", "B",
        "C", "A", "D",
        "B", "E", "A",
        "C", "B", "D"
    };

    auto start = std::chrono::high_resolution_clock::now();

    for (const std::string& key : workload)
    {
        int result = cache.get(key);

        if (result == -1)
        {
            misses++;
            cache.put(key, 1);
        }
        else
        {
            hits++;
        }
    }

    auto end = std::chrono::high_resolution_clock::now();

    auto duration =
        std::chrono::duration_cast<std::chrono::microseconds>(
            end - start
        ).count();

    double hitRatio =
        (static_cast<double>(hits) / workload.size()) * 100;

    std::cout << "\n--- NeuralCache FIFO Benchmark ---\n";

    std::cout << "Total Requests: " << workload.size() << "\n";
    std::cout << "Cache Hits: " << hits << "\n";
    std::cout << "Cache Misses: " << misses << "\n";
    std::cout << "Hit Ratio: " << hitRatio << "%\n";
    std::cout << "Execution Time: " << duration << " microseconds\n";
}



int main()
{
    benchmarkCache();
    benchmarkLFU();
    benchmarkFIFO();

    return 0;
}