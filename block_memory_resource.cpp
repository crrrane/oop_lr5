#include "block_memory_resource.h"
#include <memory>

BlockMemoryResource::BlockMemoryResource(std::pmr::memory_resource* upstream) 
    : upstream(upstream) {}

BlockMemoryResource::~BlockMemoryResource() {
    for (auto& [key, block] : blocks) {
        if (block.used) {
            upstream->deallocate(block.ptr, block.size);
        }
    }
    blocks.clear();
}

void* BlockMemoryResource::do_allocate(std::size_t bytes, std::size_t alignment) {
    for (auto& [key, block] : blocks) {
        if (!block.used && block.size >= bytes) {
            block.used = true;
            return block.ptr;
        }
    }
    

    void* ptr = upstream->allocate(bytes, alignment);
    blocks[ptr] = BlockInfo{ptr, bytes, true};
    return ptr;
}

void BlockMemoryResource::do_deallocate(void* p, std::size_t bytes, std::size_t alignment) {
    auto it = blocks.find(p);
    if (it != blocks.end()) {
        it->second.used = false;
    }
}

bool BlockMemoryResource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}