#include <iostream>
#include <cassert>
#include "cache/cache.h"
#include "cache/lfu_cache.h"
#include "cache/fifo_cache.h"

int main()
{
    // Test 1: Basic insertion and retrieval
    Cache cache(3);

    cache.put("A", 100);
    assert(cache.get("A") == 100);

    std::cout << "Test 1 Passed: Basic insertion and retrieval\n";

    // Test 2: LRU eviction
    cache.put("B", 200);
    cache.put("C", 300);

    cache.get("A");      // A becomes recently used
    cache.put("D", 400); // B should be evicted

    assert(cache.get("B") == -1);
    assert(cache.get("A") == 100);
    assert(cache.get("C") == 300);
    assert(cache.get("D") == 400);

    std::cout << "Test 2 Passed: LRU eviction\n";

    // Test 3: Zero capacity
    Cache zeroCache(0);

    zeroCache.put("A", 100);

    assert(zeroCache.get("A") == -1);

    std::cout << "Test 3 Passed: Zero capacity\n";

    // Test 4: Capacity one
    Cache smallCache(1);

    smallCache.put("A", 100);
    smallCache.put("B", 200);

    assert(smallCache.get("A") == -1);
    assert(smallCache.get("B") == 200);

    std::cout << "Test 4 Passed: Capacity one\n";

    // Test 5: Updating an existing key
    Cache updateCache(2);

    updateCache.put("A", 100);
    updateCache.put("B", 200);

    updateCache.put("A", 999);

    assert(updateCache.get("A") == 999);

    updateCache.put("C", 300);

    assert(updateCache.get("B") == -1);
    assert(updateCache.get("A") == 999);
    assert(updateCache.get("C") == 300);

    std::cout << "Test 5 Passed: Updating existing key\n";

    // Test 6: Repeated access
    Cache accessCache(3);

    accessCache.put("A", 100);
    accessCache.put("B", 200);
    accessCache.put("C", 300);

    accessCache.get("A");
    accessCache.get("B");
    accessCache.get("A");

    accessCache.put("D", 400);

    assert(accessCache.get("C") == -1);
    assert(accessCache.get("A") == 100);
    assert(accessCache.get("B") == 200);
    assert(accessCache.get("D") == 400);

    std::cout << "Test 6 Passed: Repeated access\n";

    // Test 7: LFU eviction
    LFUCache lfuCache(2);

    lfuCache.put("A", 100);
    lfuCache.put("B", 200);

    lfuCache.get("A");

    lfuCache.put("C", 300);

    assert(lfuCache.get("B") == -1);
    assert(lfuCache.get("A") == 100);
    assert(lfuCache.get("C") == 300);

    std::cout << "Test 7 Passed: LFU eviction\n";

    // Test 8: LRU tie-breaker in LFU
    LFUCache tieCache(2);

    tieCache.put("A", 100);
    tieCache.put("B", 200);

    tieCache.get("A");
    tieCache.get("B");

    tieCache.put("C", 300);

    assert(tieCache.get("A") == -1);
    assert(tieCache.get("B") == 200);
    assert(tieCache.get("C") == 300);

    std::cout << "Test 8 Passed: LRU tie-breaker\n";

    // Test 9: FIFO eviction
    FIFOCache fifoCache(2);

    fifoCache.put("A", 100);
    fifoCache.put("B", 200);

    fifoCache.get("A"); // Access should NOT change insertion order

    fifoCache.put("C", 300); // A should be evicted

    assert(fifoCache.get("A") == -1);
    assert(fifoCache.get("B") == 200);
    assert(fifoCache.get("C") == 300);

    std::cout << "Test 9 Passed: FIFO eviction\n";

    // Test 10: LFU zero capacity
    LFUCache zeroLFU(0);

    zeroLFU.put("A", 100);

    assert(zeroLFU.get("A") == -1);

    std::cout << "Test 10 Passed: LFU zero capacity\n";

    // Test 11: FIFO zero capacity
    FIFOCache zeroFIFO(0);

    zeroFIFO.put("A", 100);

    assert(zeroFIFO.get("A") == -1);

    std::cout << "Test 11 Passed: FIFO zero capacity\n";

    // Test 12: FIFO update existing key
    FIFOCache updateFIFO(2);

    updateFIFO.put("A", 100);
    updateFIFO.put("B", 200);

    updateFIFO.put("A", 999);

    assert(updateFIFO.get("A") == 999);

    updateFIFO.put("C", 300);

    assert(updateFIFO.get("A") == -1);
    assert(updateFIFO.get("B") == 200);
    assert(updateFIFO.get("C") == 300);

    std::cout << "Test 12 Passed: FIFO update existing key\n";

    // Test 13: FIFO capacity one
    FIFOCache smallFIFO(1);

    smallFIFO.put("A", 100);
    smallFIFO.put("B", 200);

    assert(smallFIFO.get("A") == -1);
    assert(smallFIFO.get("B") == 200);

    std::cout << "Test 13 Passed: FIFO capacity one\n";
    // Test 14: LFU update existing key
    LFUCache updateLFU(2);

    updateLFU.put("A", 100);
    updateLFU.put("B", 200);

    updateLFU.put("A", 999);

    assert(updateLFU.get("A") == 999);

    updateLFU.put("C", 300);

    // B should be evicted because updating A increased its frequency
    assert(updateLFU.get("B") == -1);
    assert(updateLFU.get("A") == 999);
    assert(updateLFU.get("C") == 300);

    std::cout << "Test 14 Passed: LFU update existing key\n";

    return 0;
}