#pragma once
#include <memory_resource>
#include <map>
#include <cstddef>

class BlockMemoryResource : public std::pmr::memory_resource {
private:
    struct BlockInfo {
        void* ptr;
        std::size_t size;
        bool used;
    };
    
    std::map<void*, BlockInfo> blocks;
    std::pmr::memory_resource* upstream;
    
    void* do_allocate(std::size_t bytes, std::size_t alignment) override;
    void do_deallocate(void* p, std::size_t bytes, std::size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;

public:
    explicit BlockMemoryResource(std::pmr::memory_resource* upstream = std::pmr::get_default_resource());
    ~BlockMemoryResource();

    BlockMemoryResource(const BlockMemoryResource&) = delete;
    BlockMemoryResource& operator=(const BlockMemoryResource&) = delete;
};