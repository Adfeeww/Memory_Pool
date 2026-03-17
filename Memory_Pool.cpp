#include "Memory_Pool.h"

Pool::Pool(size_t chunkSize, size_t blockSize) 
    : chunk_size(chunkSize < sizeof(Node) ? sizeof(Node) : chunkSize),
    block_size(blockSize),
    free_list(nullptr)
{
    allocate_block();
}

Pool::~Pool() {
    for (auto block : blocks) {
        std::free(block);
    }
}

//从内存池分配内存
void* Pool::allocate() {
    std::unique_lock<std::mutex> lock(mtx);

    if (!free_list) {
        allocate_block();
    }

    Node* node = free_list;
    free_list = free_list->next;

    return node;
}

//将内存归坏内存池
void Pool::deallocate(void* ptr) {
    if (!ptr) return;

    std::unique_lock<std::mutex> lock(mtx);

    Node* node = (Node*)ptr;
    node->next = free_list;
    free_list = node;
}

//分配大块内存池
void Pool::allocate_block()
{
    //分配一大块内存
    char* block = (char*)malloc(block_size);

    if (!block) throw std::bad_alloc();
    
    blocks.push_back(block);

    //小块内存的数量
    size_t count = block_size / chunk_size;
    //将小块内存连成链表
    for (size_t i = 0; i < count; i++) {
        Node* node = (Node*)(block + i * chunk_size);
        node->next = free_list;
        free_list = node;
    }
}
