#pragma once
#include <memory_resource>
#include <iterator>
#include <stdexcept>
#include <memory>

template<typename T>
class dynamic_array {
private:
    std::pmr::polymorphic_allocator<T> allocator;
    T* data_;
    size_t size_;
    size_t capacity_;

public:
    class iterator {
    private:
        T* ptr_;
    
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;
        
        explicit iterator(T* ptr) : ptr_(ptr) {}
        
        reference operator*() const { return *ptr_; }
        pointer operator->() { return ptr_; }
        
        iterator& operator++() {
            ++ptr_;
            return *this;
        }
        
        iterator operator++(int) {
            iterator temp = *this;
            ++ptr_;
            return temp;
        }
        
        bool operator==(const iterator& other) const { return ptr_ == other.ptr_; }
        bool operator!=(const iterator& other) const { return ptr_ != other.ptr_; }
    };
    
    class const_iterator {
    private:
        const T* ptr_;
    
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = const T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;
        
        explicit const_iterator(const T* ptr) : ptr_(ptr) {}
        
        reference operator*() const { return *ptr_; }
        pointer operator->() { return ptr_; }
        
        const_iterator& operator++() {
            ++ptr_;
            return *this;
        }
        
        const_iterator operator++(int) {
            const_iterator temp = *this;
            ++ptr_;
            return temp;
        }
        
        bool operator==(const const_iterator& other) const { return ptr_ == other.ptr_; }
        bool operator!=(const const_iterator& other) const { return ptr_ != other.ptr_; }
    };

    dynamic_array(std::pmr::memory_resource* mr = std::pmr::get_default_resource()) 
        : allocator(mr), data_(nullptr), size_(0), capacity_(0) {}
    
    dynamic_array(size_t initial_capacity, std::pmr::memory_resource* mr = std::pmr::get_default_resource())
        : allocator(mr), size_(0), capacity_(initial_capacity) {
        data_ = allocator.allocate(capacity_);
    }
    
    ~dynamic_array() {
        clear();
        if (data_) {
            allocator.deallocate(data_, capacity_);
        }
    }
    
    dynamic_array(const dynamic_array& other) 
        : allocator(other.allocator), size_(other.size_), capacity_(other.capacity_) {
        data_ = allocator.allocate(capacity_);
        for (size_t i = 0; i < size_; ++i) {
            std::construct_at(&data_[i], other.data_[i]);
        }
    }
    
    dynamic_array(dynamic_array&& other) noexcept 
        : allocator(std::move(other.allocator)), data_(other.data_), 
          size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    
    dynamic_array& operator=(const dynamic_array& other) {
        if (this != &other) {
            clear();
            if (capacity_ < other.capacity_) {
                if (data_) {
                    allocator.deallocate(data_, capacity_);
                }
                capacity_ = other.capacity_;
                data_ = allocator.allocate(capacity_);
            }
            size_ = other.size_;
            for (size_t i = 0; i < size_; ++i) {
                std::construct_at(&data_[i], other.data_[i]);
            }
        }
        return *this;
    }
    
    dynamic_array& operator=(dynamic_array&& other) noexcept {
        if (this != &other) {
            clear();
            if (data_) {
                allocator.deallocate(data_, capacity_);
            }
            
            data_ = other.data_;
            size_ = other.size_;
            capacity_ = other.capacity_;
            allocator = std::move(other.allocator);
            
            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }
    
    void push_back(const T& value) {
        if (size_ >= capacity_) {
            reserve(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        std::construct_at(&data_[size_], value);
        ++size_;
    }
    
    void push_back(T&& value) {
        if (size_ >= capacity_) {
            reserve(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        std::construct_at(&data_[size_], std::move(value));
        ++size_;
    }
    
    void pop_back() {
        if (size_ > 0) {
            data_[size_ - 1].~T();
            --size_;
        }
    }
    
    void clear() {
        for (size_t i = 0; i < size_; ++i) {
            data_[i].~T();
        }
        size_ = 0;
    }
    
    T& operator[](size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return data_[index];
    }
    
    const T& operator[](size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return data_[index];
    }
    
    T& front() {
        if (size_ == 0) throw std::out_of_range("Array is empty");
        return data_[0];
    }
    
    T& back() {
        if (size_ == 0) throw std::out_of_range("Array is empty");
        return data_[size_ - 1];
    }
    
    const T& front() const {
        if (size_ == 0) throw std::out_of_range("Array is empty");
        return data_[0];
    }
    
    const T& back() const {
        if (size_ == 0) throw std::out_of_range("Array is empty");
        return data_[size_ - 1];
    }
    
    void reserve(size_t new_capacity) {
        if (new_capacity > capacity_) {
            T* new_data = allocator.allocate(new_capacity);
            for (size_t i = 0; i < size_; ++i) {
                std::construct_at(&new_data[i], std::move(data_[i]));
                data_[i].~T();
            }
            if (data_) {
                allocator.deallocate(data_, capacity_);
            }
            data_ = new_data;
            capacity_ = new_capacity;
        }
    }
    
    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }
    
    iterator begin() { return iterator(data_); }
    iterator end() { return iterator(data_ + size_); }
    const_iterator begin() const { return const_iterator(data_); }
    const_iterator end() const { return const_iterator(data_ + size_); }
    const_iterator cbegin() const { return const_iterator(data_); }
    const_iterator cend() const { return const_iterator(data_ + size_); }
};