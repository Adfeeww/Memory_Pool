#pragma once
#ifndef POOL_H
#define POOL_H

#include <stddef.h>
#include <iostream>
#include <vector>
#include <mutex>

class Pool
{
public:
    Pool(size_t chunkSize, size_t blockSize = 4096);
    ~Pool();

    void* allocate();

    void deallocate(void* ptr);

private:
    void allocate_block();

private:
    struct Node
    {
        Node* next;
    };

    size_t block_size;  //每一块大小
    size_t chunk_size;  //单个对象大小
    Node* free_list;    //空闲链表

    std::vector<void*> blocks;  //保存所有 malloc 的块

    std::mutex mtx;     //线程安全
};


#endif