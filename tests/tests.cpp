#include <gtest/gtest.h>
#include "../src/dyn_arr.hpp"
#include "../src/mem_res.hpp"

// Memory Resource Tests
TEST(MemoryResourceTest, BasicAllocation) {
    fixed_list_memory_resource mr(100);
    
    void* ptr1 = mr.allocate(10);
    void* ptr2 = mr.allocate(20);
    
    EXPECT_NE(ptr1, nullptr);
    EXPECT_NE(ptr2, nullptr);
    
    mr.deallocate(ptr1, 10);
    mr.deallocate(ptr2, 20);
}

TEST(MemoryResourceTest, IsEqual) {
    fixed_list_memory_resource mr1(100);
    fixed_list_memory_resource mr2(100);
    
    EXPECT_TRUE(mr1.is_equal(mr1));
    EXPECT_TRUE(mr2.is_equal(mr2));
    EXPECT_FALSE(mr1.is_equal(mr2));
}

// Dynamic Array Tests
TEST(DynamicArrayTest, BasicOperations) {
    dynamic_array<int> arr;
    
    EXPECT_TRUE(arr.empty());
    EXPECT_EQ(arr.size(), 0);
    EXPECT_EQ(arr.capacity(), 0);
    
    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);
    
    EXPECT_FALSE(arr.empty());
    EXPECT_EQ(arr.size(), 3);
    EXPECT_GE(arr.capacity(), 3);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 3);
}

TEST(DynamicArrayTest, FrontAndBack) {
    dynamic_array<int> arr;
    arr.push_back(10);
    arr.push_back(20);
    arr.push_back(30);
    
    EXPECT_EQ(arr.front(), 10);
    EXPECT_EQ(arr.back(), 30);
    
    arr.front() = 100;
    arr.back() = 300;
    
    EXPECT_EQ(arr[0], 100);
    EXPECT_EQ(arr[2], 300);
}

TEST(DynamicArrayTest, PopBack) {
    dynamic_array<int> arr;
    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);
    
    EXPECT_EQ(arr.size(), 3);
    arr.pop_back();
    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr.back(), 2);
    arr.pop_back();
    EXPECT_EQ(arr.size(), 1);
    EXPECT_EQ(arr.back(), 1);
    arr.pop_back();
    EXPECT_TRUE(arr.empty());
}

TEST(DynamicArrayTest, Clear) {
    dynamic_array<int> arr;
    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);
    
    EXPECT_EQ(arr.size(), 3);
    arr.clear();
    EXPECT_TRUE(arr.empty());
    EXPECT_EQ(arr.size(), 0);
}

TEST(DynamicArrayTest, Reserve) {
    dynamic_array<int> arr;
    EXPECT_EQ(arr.capacity(), 0);
    
    arr.reserve(10);
    EXPECT_GE(arr.capacity(), 10);
    EXPECT_TRUE(arr.empty());
    
    arr.push_back(1);
    arr.push_back(2);
    EXPECT_EQ(arr.size(), 2);
    EXPECT_GE(arr.capacity(), 10);
}

TEST(DynamicArrayTest, Iterators) {
    dynamic_array<int> arr;
    for (int i = 0; i < 5; ++i) {
        arr.push_back(i * 10);
    }
    
    // Test iterator
    int expected = 0;
    for (auto it = arr.begin(); it != arr.end(); ++it) {
        EXPECT_EQ(*it, expected);
        expected += 10;
    }
    
    // Test const iterator
    expected = 0;
    for (auto it = arr.cbegin(); it != arr.cend(); ++it) {
        EXPECT_EQ(*it, expected);
        expected += 10;
    }
    
    // Test range-based for loop
    expected = 0;
    for (const auto& val : arr) {
        EXPECT_EQ(val, expected);
        expected += 10;
    }
}

TEST(DynamicArrayTest, IteratorOperations) {
    dynamic_array<int> arr;
    arr.push_back(10);
    arr.push_back(20);
    arr.push_back(30);
    
    auto it1 = arr.begin();
    auto it2 = arr.begin();
    
    EXPECT_EQ(it1, it2);
    EXPECT_EQ(*it1, 10);
    
    ++it1;
    EXPECT_NE(it1, it2);
    EXPECT_EQ(*it1, 20);
    
    auto it3 = it1++;
    EXPECT_EQ(*it3, 20);
    EXPECT_EQ(*it1, 30);
}

TEST(DynamicArrayTest, CopyConstructor) {
    dynamic_array<int> arr1;
    arr1.push_back(1);
    arr1.push_back(2);
    arr1.push_back(3);
    
    dynamic_array<int> arr2(arr1);
    
    EXPECT_EQ(arr1.size(), arr2.size());
    for (size_t i = 0; i < arr1.size(); ++i) {
        EXPECT_EQ(arr1[i], arr2[i]);
    }
}

TEST(DynamicArrayTest, MoveConstructor) {
    dynamic_array<int> arr1;
    arr1.push_back(1);
    arr1.push_back(2);
    arr1.push_back(3);
    
    dynamic_array<int> arr2(std::move(arr1));
    
    EXPECT_EQ(arr2.size(), 3);
    EXPECT_EQ(arr2[0], 1);
    EXPECT_EQ(arr2[1], 2);
    EXPECT_EQ(arr2[2], 3);
    EXPECT_EQ(arr1.size(), 0); // NOLINT(bugprone-use-after-move)
}

TEST(DynamicArrayTest, AssignmentOperator) {
    dynamic_array<int> arr1;
    arr1.push_back(1);
    arr1.push_back(2);
    
    dynamic_array<int> arr2;
    arr2 = arr1;
    
    EXPECT_EQ(arr1.size(), arr2.size());
    for (size_t i = 0; i < arr1.size(); ++i) {
        EXPECT_EQ(arr1[i], arr2[i]);
    }
}

// Integration Tests
TEST(IntegrationTest, WithMemoryResource) {
    fixed_list_memory_resource mr(1024);
    dynamic_array<int> arr(&mr);
    
    for (int i = 0; i < 10; ++i) {
        arr.push_back(i);
    }
    
    EXPECT_EQ(arr.size(), 10);
    for (int i = 0; i < 10; ++i) {
        EXPECT_EQ(arr[i], i);
    }
}

TEST(IntegrationTest, ComplexTypeWithMemoryResource) {
    struct TestStruct {
        int id;
        double value;
        std::string name;
        
        TestStruct(int i, double v, const std::string& n) : id(i), value(v), name(n) {}
    };
    
    fixed_list_memory_resource mr(2048);
    dynamic_array<TestStruct> arr(&mr);
    
    arr.push_back(TestStruct(1, 3.14, "first"));
    arr.push_back(TestStruct(2, 2.71, "second"));
    arr.push_back(TestStruct(3, 1.41, "third"));
    
    EXPECT_EQ(arr.size(), 3);
    EXPECT_EQ(arr[0].id, 1);
    EXPECT_EQ(arr[0].name, "first");
    EXPECT_EQ(arr[1].id, 2);
    EXPECT_EQ(arr[2].id, 3);
}

TEST(IntegrationTest, MemoryReuse) {
    fixed_list_memory_resource mr(512);
    
    // First allocation
    dynamic_array<int> arr1(&mr);
    for (int i = 0; i < 5; ++i) {
        arr1.push_back(i);
    }
    
    // Second allocation (should reuse memory)
    dynamic_array<int> arr2(&mr);
    for (int i = 10; i < 15; ++i) {
        arr2.push_back(i);
    }
    
    EXPECT_EQ(arr1.size(), 5);
    EXPECT_EQ(arr2.size(), 5);
    
    // Verify data integrity
    for (int i = 0; i < 5; ++i) {
        EXPECT_EQ(arr1[i], i);
        EXPECT_EQ(arr2[i], i + 10);
    }
}

TEST(IntegrationTest, OutOfMemoryScenario) {
    fixed_list_memory_resource mr(100); // Small pool
    
    dynamic_array<int> arr(&mr);
    
    // This should work
    for (int i = 0; i < 5; ++i) {
        arr.push_back(i);
    }
    
    // This should throw bad_alloc when memory is exhausted
    EXPECT_THROW({
        while (true) {
            arr.push_back(42);
        }
    }, std::bad_alloc);
}