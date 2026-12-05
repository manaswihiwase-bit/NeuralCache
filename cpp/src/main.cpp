#include <iostream>
#include "cache/Cache.h"

int main() {

    Cache myCache(3);

    myCache.put("A", 100);
    myCache.put("B", 200);
    myCache.put("C", 300);

    std::cout << "A: " << myCache.get("A") << std::endl;
    std::cout << "B: " << myCache.get("B") << std::endl;
    std::cout << "D: " << myCache.get("D") << std::endl;

    return 0;
}