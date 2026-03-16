#include <iostream>
#include <vector>
#include "Memory_Pool.h"

int main() {
    Pool pool(1024);

    std::vector<void*> ptrs;

    //分配10个节点
    for (int i = 0; i < 10; i++) {
        void* p = pool.allocate();
        std::cout << "allocate: " << p << std::endl;
        ptrs.push_back(p);
    }

    //释放5个
    for (int i = 0; i < 5; i++) {
        pool.deallocate(ptrs[i]);
        std::cout << "deallocate: " << ptrs[i] << std::endl;
    }

    // 再申请5个
    for (int i = 0; i < 5; i++) {
        void* p = pool.allocate();
        std::cout << "allocate again: " << p << std::endl;
    }

    //压力测试
    for (int i = 0; i < 100000; i++) {
        void* p = pool.allocate();
        pool.deallocate(p);
    }

    return 0;
}