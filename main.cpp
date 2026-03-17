#include <iostream>
#include <vector>
#include <string>
#include "Memory_Pool.h"

// 测试用的简单类型
struct Test {
    int x;
    Test(int v) : x(v) {
        std::cout << "Test construct: " << v << std::endl;
    }

    ~Test() {
        std::cout << "Test destroy: " << x << std::endl;
    }

    void print() {
        std::cout << "Test value: " << x << std::endl;
    }
};

// 测试用的复杂类型
class Person {
private:
    std::string name;
    int age;

public:
    Person(const std::string& n, int a) : name(n), age(a) {
        std::cout << "Person construct: " << name << ", " << age << std::endl;
    }

    ~Person() {
        std::cout << "Person destroy: " << name << std::endl;
    }

    void introduce() {
        std::cout << "I am " << name << ", " << age << " years old" << std::endl;
    }
};

// 测试用的POD类型
typedef struct {
    int x;
    int y;
} Point;

int main() {
    std::cout << "=== 测试1: 基本智能指针功能 ===" << std::endl;
    {
        Pool pool(sizeof(Test));
        
        // 创建对象
        auto obj1 = pool.make<Test>(100);
        obj1->print();
        
        // 离开作用域自动释放
    }
    std::cout << "\n=== 测试2: 移动语义 ===" << std::endl;
    {
        Pool pool(sizeof(Test));
        
        auto obj1 = pool.make<Test>(200);
        std::cout << "obj1 value: " << obj1->x << std::endl;
        
        // 移动语义
        auto obj2 = std::move(obj1);
        std::cout << "After move - obj2 value: " << obj2->x << std::endl;
        
        // obj1 现在为空
    }
    std::cout << "\n=== 测试3: 复杂类型 ===" << std::endl;
    {
        Pool pool(sizeof(Person));
        
        auto person = pool.make<Person>("Alice", 30);
        person->introduce();
    }
    std::cout << "\n=== 测试4: POD类型 ===" << std::endl;
    {
        Pool pool(sizeof(Point));
        
        auto point = pool.make<Point>();
        point->x = 10;
        point->y = 20;
        std::cout << "Point: (" << point->x << ", " << point->y << ")" << std::endl;
    }
    std::cout << "\n=== 测试5: 批量创建 ===" << std::endl;
    {
        Pool pool(sizeof(Test));
        
        std::vector<decltype(pool.make<Test>(0))> objects;
        
        // 创建多个对象
        for (int i = 0; i < 5; i++) {
            objects.push_back(pool.make<Test>(100 + i));
        }
        
        // 访问对象
        for (int i = 0; i < objects.size(); i++) {
            std::cout << "Object " << i << " value: " << objects[i]->x << std::endl;
        }
    }
    std::cout << "\n=== 测试6: reset功能 ===" << std::endl;
    {
        Pool pool(sizeof(Test));
        
        auto obj = pool.make<Test>(300);
        std::cout << "Initial value: " << obj->x << std::endl;
        
        obj.reset();
        std::cout << "After reset" << std::endl;
    }
    std::cout << "\n=== 测试7: 传统内存池接口 ===" << std::endl;
    {
        Pool pool(1024);
        
        // 分配内存
        void* p1 = pool.allocate();
        void* p2 = pool.allocate();
        std::cout << "Allocated: " << p1 << ", " << p2 << std::endl;
        
        // 释放内存
        pool.deallocate(p1);
        pool.deallocate(p2);
        std::cout << "Deallocated" << std::endl;
    }
    std::cout << "\n=== 测试8: 压力测试 ===" << std::endl;
    {
        Pool pool(sizeof(Test));
        
        for (int i = 0; i < 10000; i++) {
            auto obj = pool.make<Test>(i);
            // 短暂使用后自动释放
        }
        std::cout << "Stress test completed" << std::endl;
    }
    
    std::cout << "\n=== 所有测试完成 ===" << std::endl;
    return 0;
}