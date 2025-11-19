#include <iostream>
#include "block_memory_resource.h"
#include "forward_list.h"

struct ComplexType {
    int id;
    double value;
    std::string name;
    
    ComplexType(int i = 0, double v = 0.0, const std::string& n = "") 
        : id(i), value(v), name(n) {}
    
    friend std::ostream& operator<<(std::ostream& os, const ComplexType& obj) {
        return os << "ComplexType{id=" << obj.id << ", value=" << obj.value 
                  << ", name=\"" << obj.name << "\"}";
    }
};

void demonstrate_with_ints() {
    std::cout << "=== Demonstration with int ===" << std::endl;

    BlockMemoryResource block_resource;

    ForwardList<int> list(&block_resource);

    for (int i = 0; i < 5; ++i) {
        list.push_front(i * 10);
    }

    std::cout << "List contents: ";
    for (auto it = list.begin(); it != list.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;

    std::cout << "Range-based for: ";
    for (const auto& item : list) {
        std::cout << item << " ";
    }
    std::cout << std::endl;

    while (!list.empty()) {
        std::cout << "Removing: " << list.front() << std::endl;
        list.pop_front();
    }
}

void demonstrate_with_complex_types() {
    std::cout << "\n=== Demonstration with ComplexType ===" << std::endl;
    
    BlockMemoryResource block_resource;
    ForwardList<ComplexType> list(&block_resource);

    list.emplace_front(1, 3.14, "First");
    list.emplace_front(2, 2.71, "Second");
    list.emplace_front(3, 1.41, "Third");
    
    std::cout << "List contents:" << std::endl;
    for (auto it = list.begin(); it != list.end(); ++it) {
        std::cout << "  " << *it << std::endl;
    }
    
    std::cout << "\nCopying list:" << std::endl;
    ForwardList<ComplexType> list_copy = list;
    
    std::cout << "Original: ";
    for (const auto& item : list) {
        std::cout << item.id << " ";
    }
    std::cout << std::endl;
    
    std::cout << "Copy: ";
    for (const auto& item : list_copy) {
        std::cout << item.id << " ";
    }
    std::cout << std::endl;
}

void demonstrate_memory_reuse() {
    std::cout << "\n=== Demonstration of memory reuse ===" << std::endl;
    
    BlockMemoryResource block_resource;
    
    {
        ForwardList<int> list(&block_resource);
        
        std::cout << "Allocating memory for 3 elements:" << std::endl;
        for (int i = 0; i < 3; ++i) {
            list.push_front(i);
            std::cout << "Added: " << i << std::endl;
        }
        
        std::cout << "Releasing memory:" << std::endl;
    }
    
    std::cout << "When exiting the block, memory will be freed in BlockMemoryResource destructor" << std::endl;
}

int main() {
    demonstrate_with_ints();
    demonstrate_with_complex_types();
    demonstrate_memory_reuse();
    
    return 0;
}