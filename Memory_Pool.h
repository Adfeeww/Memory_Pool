#pragma once
#ifndef POOL_H
#define POOL_H

#include <stddef.h>
#include <iostream>
#include <vector>
#include <mutex>
#include <utility>

template <typename T>
class PoolPtr;

class Pool
{
public:
    Pool(size_t chunkSize, size_t blockSize = 4096);
    ~Pool();

    void* allocate();

    void deallocate(void* ptr);

    //接收任意参数，用这些参数在当前内存池上构造一个T类型的对象，返回PoolPtr<T>RAII智能指针，接管这个对象的内存所有权
    //forward:保持参数的原始属性，实现完美转发
    //Args:能接受所有类型的参数（左值、右值等）
    template<typename T, typename... Args>
    auto make(Args&&... args) {
        return PoolPtr<T>(*this, std::forward<Args>(args)...);
    }

private:
    struct Node
    {
        Node* next;
    };

    void allocate_block();

    size_t block_size;  
    size_t chunk_size;  
    Node* free_list;    

    std::vector<void*> blocks;  
    std::mutex mtx;    
};

template<typename T>
class PoolPtr {
public:
    template<typename... Args>
    PoolPtr(Pool& pool, Args&&... args) : pool_(pool)
    {
        //从内存池上分配小块内存，转为T*类型
        ptr_ = static_cast<T*>(pool_.allocate());
        //在已分配的内存上构造T对象（完美转发参数）
        new (ptr_) T(std::forward<Args>(args)...);
    }

    ~PoolPtr() {
        if (ptr_) {
            ptr_->~T();
            pool_.deallocate(ptr_);
        }
    }

    //禁拷贝
    PoolPtr(const PoolPtr&) = delete;
    PoolPtr& operator=(const PoolPtr&) = delete;

    //支持移动
    PoolPtr(PoolPtr&& other) noexcept : pool_(other.pool_), ptr_(other.ptr_) {
        other.ptr_ = nullptr;
    }

    PoolPtr& operator=(PoolPtr&& other) noexcept {
        if (this != &other) {
            reset();
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }

    T* operator->() { return ptr_; }
    T& operator*() { return *ptr_; }
    T* get() { return ptr_; }

    void reset() {
        if (ptr_) {
            ptr_->~T();
            pool_.deallocate(ptr_);
            ptr_ = nullptr;
        }
    }

private:
    Pool& pool_;
    T* ptr_ = nullptr;
};


#endif