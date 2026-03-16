#pragma once
#ifndef POOL_H
#define POOL_H

#include <stddef.h>
#include <iostream>

class Pool
{
public:
    Pool(size_t size);
    ~Pool();

    void* allocate();

    void deallocate(void* ptr);

private:
    struct Node
    {
        Node* next;
    };

    Node* free_list;
};


#endif