#ifndef NODE_H
#define NODE_H

#include <string>

struct Node
{
    std::string key;
    int value;

    Node* prev;
    Node* next;

    Node(std::string k, int v)
    {
        key = k;
        value = v;
        prev = nullptr;
        next = nullptr;
    }
};

#endif