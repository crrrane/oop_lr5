#pragma once
#include <memory_resource>

template<typename T>
class ForwardList {
private:
    struct Node {
        T data;
        Node* next;
        
        template<typename... Args>
        Node(Node* next_node, Args&&... args) 
            : data(std::forward<Args>(args)...), next(next_node) {}
    };
    
    Node* head = nullptr;
    std::pmr::polymorphic_allocator<Node> allocator;

public:
    using value_type = T;
    
    ForwardList() : allocator(std::pmr::get_default_resource()) {}
    explicit ForwardList(std::pmr::memory_resource* resource) : allocator(resource) {}

    ForwardList(const ForwardList& other) 
        : allocator(other.allocator.resource()) {  
        if (other.head) {
            Node* current = other.head;
            Node* prev = nullptr;
            
            while (current) {
                Node* new_node = allocator.allocate(1);
                std::allocator_traits<std::pmr::polymorphic_allocator<Node>>::construct(
                    allocator, new_node, nullptr, current->data);
                
                if (prev) {
                    prev->next = new_node;
                } else {
                    head = new_node;
                }
                prev = new_node;
                current = current->next;
            }
        }
    }

    ForwardList& operator=(const ForwardList& other) {
        if (this != &other) {
            clear();
            if (other.head) {
                Node* current = other.head;
                Node* prev = nullptr;
                
                while (current) {
                    Node* new_node = allocator.allocate(1);
                    std::allocator_traits<std::pmr::polymorphic_allocator<Node>>::construct(
                        allocator, new_node, nullptr, current->data);
                    
                    if (prev) {
                        prev->next = new_node;
                    } else {
                        head = new_node;
                    }
                    prev = new_node;
                    current = current->next;
                }
            }
        }
        return *this;
    }
    
    ~ForwardList() {
        clear();
    }
    
    void clear() {
        Node* current = head;
        while (current) {
            Node* next = current->next;
            std::allocator_traits<std::pmr::polymorphic_allocator<Node>>::destroy(allocator, current);
            allocator.deallocate(current, 1);
            current = next;
        }
        head = nullptr;
    }
    
    void push_front(const T& value) {
        Node* new_node = allocator.allocate(1);
        std::allocator_traits<std::pmr::polymorphic_allocator<Node>>::construct(
            allocator, new_node, head, value);
        head = new_node;
    }
    
    void push_front(T&& value) {
        Node* new_node = allocator.allocate(1);
        std::allocator_traits<std::pmr::polymorphic_allocator<Node>>::construct(
            allocator, new_node, head, std::move(value));
        head = new_node;
    }
    
    template<typename... Args>
    void emplace_front(Args&&... args) {
        Node* new_node = allocator.allocate(1);
        std::allocator_traits<std::pmr::polymorphic_allocator<Node>>::construct(
            allocator, new_node, head, std::forward<Args>(args)...);
        head = new_node;
    }
    
    void pop_front() {
        if (head) {
            Node* to_delete = head;
            head = head->next;
            std::allocator_traits<std::pmr::polymorphic_allocator<Node>>::destroy(allocator, to_delete);
            allocator.deallocate(to_delete, 1);
        }
    }
    
    bool empty() const {
        return head == nullptr;
    }
    
    T& front() {
        return head->data;
    }
    
    const T& front() const {
        return head->data;
    }
    
    class Iterator {
    private:
        Node* current;
        
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;
        
        explicit Iterator(Node* node = nullptr) : current(node) {}
        
        reference operator*() const {
            return current->data;
        }
        
        pointer operator->() const {
            return &current->data;
        }
        
        Iterator& operator++() {
            current = current->next;
            return *this;
        }
        
        Iterator operator++(int) {
            Iterator temp = *this;
            ++(*this);
            return temp;
        }
        
        bool operator==(const Iterator& other) const {
            return current == other.current;
        }
        
        bool operator!=(const Iterator& other) const {
            return current != other.current;
        }
    };
    
    Iterator begin() {
        return Iterator(head);
    }
    
    Iterator end() {
        return Iterator(nullptr);
    }
    
    Iterator begin() const {
        return Iterator(head);
    }
    
    Iterator end() const {
        return Iterator(nullptr);
    }
};