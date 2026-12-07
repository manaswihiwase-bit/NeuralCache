#ifndef CACHE_H
#define CACHE_H

#include <unordered_map>
#include <string>
#include <cstddef>
#include "cache/node.h"

class Cache
{
private:
    std::unordered_map<std::string, Node*> storage;

    size_t capacity;

    Node* head;
    Node* tail;

    // Add node at the front
    void addToFront(Node* node)
    {
        node->prev = nullptr;
        node->next = head;

        if (head != nullptr)
        {
            head->prev = node;
        }

        head = node;

        if (tail == nullptr)
        {
            tail = node;
        }
    }

    // Remove node from the list
    void removeNode(Node* node)
    {
        if (node->prev != nullptr)
        {
            node->prev->next = node->next;
        }
        else
        {
            head = node->next;
        }

        if (node->next != nullptr)
        {
            node->next->prev = node->prev;
        }
        else
        {
            tail = node->prev;
        }
    }

    // Move node to the front
    void moveToFront(Node* node)
    {
        if (node == head)
        {
            return;
        }

        removeNode(node);
        addToFront(node);
    }

public:
    // Constructor
    Cache(size_t cap)
        : capacity(cap), head(nullptr), tail(nullptr)
    {
    }

    // Disable copying to prevent double deletion
    Cache(const Cache&) = delete;
    Cache& operator=(const Cache&) = delete;

    // Retrieve value
    int get(const std::string& key)
    {
        auto it = storage.find(key);

        if (it == storage.end())
        {
            return -1;
        }

        Node* node = it->second;

        moveToFront(node);

        return node->value;
    }

    // Insert or update value
    void put(const std::string& key, int value)
    {
        if (capacity == 0)
        {
            return;
        }

        auto it = storage.find(key);

        // Update existing key
        if (it != storage.end())
        {
            Node* node = it->second;
            node->value = value;

            moveToFront(node);
            return;
        }

        // Create new node
        Node* newNode = new Node(key, value);

        addToFront(newNode);
        storage[key] = newNode;

        // Evict least recently used node
        if (storage.size() > capacity)
        {
            Node* lruNode = tail;

            storage.erase(lruNode->key);
            removeNode(lruNode);

            delete lruNode;
        }
    }

    // Destructor
    ~Cache()
    {
        Node* current = head;

        while (current != nullptr)
        {
            Node* nextNode = current->next;

            delete current;

            current = nextNode;
        }
    }
};

#endif