#include "mem_res.hpp"
#include <algorithm>
#include <stdexcept>

fixed_list_memory_resource::fixed_list_memory_resource(size_t size) 
    : pool_size(size), used(0) {
    memory_pool = ::operator new(size);
}

fixed_list_memory_resource::~fixed_list_memory_resource() {
    ::operator delete(memory_pool);
}

void* fixed_list_memory_resource::do_allocate(size_t bytes, size_t alignment) {
    if (used + bytes > pool_size) {
        throw std::bad_alloc();
    }
    
    void* ptr = static_cast<char*>(memory_pool) + used;
    allocations.emplace_back(ptr, bytes);
    used += bytes;
    
    return ptr;
}

void fixed_list_memory_resource::do_deallocate(void* ptr, size_t bytes, size_t alignment) {
    auto it = std::find_if(allocations.begin(), allocations.end(),
        [ptr](const auto& alloc) { return alloc.first == ptr; });
    
    if (it != allocations.end()) {
        allocations.erase(it);
    }
}

bool fixed_list_memory_resource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}