#pragma once
#include <memory_resource>
#include <list>
#include <cstddef>

class fixed_list_memory_resource : public std::pmr::memory_resource {
private:
    void* memory_pool;
    size_t pool_size;
    size_t used;
    std::list<std::pair<void*, size_t>> allocations;
    
public:
    fixed_list_memory_resource(size_t size);
    ~fixed_list_memory_resource() override;
    
    fixed_list_memory_resource(const fixed_list_memory_resource&) = delete;
    fixed_list_memory_resource& operator=(const fixed_list_memory_resource&) = delete;
    
protected:
    void* do_allocate(size_t bytes, size_t alignment) override;
    void do_deallocate(void* ptr, size_t bytes, size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;
};