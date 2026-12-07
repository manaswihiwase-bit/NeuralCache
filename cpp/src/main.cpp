#include <iostream>
#include "cache/cache.h"

int main()
{
    Cache myCache(3);

    myCache.put("A", 100);
    myCache.put("B", 200);
    myCache.put("C", 300);

    // Access A to make it recently used
    myCache.get("A");

    // Insert D — B should be evicted
    myCache.put("D", 400);

    std::cout << "After LRU eviction:\n";

    std::cout << "A: " << myCache.get("A") << std::endl;
    std::cout << "B: " << myCache.get("B") << std::endl;
    std::cout << "C: " << myCache.get("C") << std::endl;
    std::cout << "D: " << myCache.get("D") << std::endl;

    return 0;
}
