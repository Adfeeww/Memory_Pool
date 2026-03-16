#include "Memory_Pool.h"

Pool::Pool(size_t size) {
    free_list = nullptr;

    //分配一大块内存
    char* block = (char*)malloc(size);
    //一小块内存的大小
    size_t node_size = sizeof(Node);
    //小块内存的数量
    size_t count = size / node_size;
    //将小块内存连成链表
    for (size_t i = 0; i < count; i++) {
        Node* node = (Node*)(block + i * sizeof(Node));
        node->next = free_list;
        free_list = node;
    }
}

Pool::~Pool() {

}

void* Pool::allocate() {
    if (!free_list) return nullptr;

    Node* node = free_list;
    free_list = free_list->next;

    return node;
}

void Pool::deallocate(void* ptr) {
    Node* node = (Node*)ptr;
    node->next = free_list;
    free_list = node;

}