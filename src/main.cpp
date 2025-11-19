#include "mem_res.hpp"
#include "dyn_arr.hpp"  
#include <iostream>
#include <string>

struct person {
    std::string name;
    int age;
    double salary;
    
    person() : name(""), age(0), salary(0.0) {}
    person(const std::string& n, int a, double s) : name(n), age(a), salary(s) {}
    
    friend std::ostream& operator<<(std::ostream& os, const person& p) {
        os << "Person{name: " << p.name << ", age: " << p.age << ", salary: " << p.salary << "}";
        return os;
    }
};

void demonstrate_with_ints() {
    std::cout << "=== Demonstrating with ints ===" << std::endl;
    
    fixed_list_memory_resource mr(1024);
    dynamic_array<int> arr(&mr);
    
    for (int i = 0; i < 10; ++i) {
        arr.push_back(i * i);
    }
    
    std::cout << "Array elements: ";
    for (auto it = arr.begin(); it != arr.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
    
    std::cout << "Range-based for: ";
    for (const auto& elem : arr) {
        std::cout << elem << " ";
    }
    std::cout << std::endl;
    
    std::cout << "Size: " << arr.size() << ", Capacity: " << arr.capacity() << std::endl;
}

void demonstrate_with_complex_type() {
    std::cout << "\n=== Demonstrating with complex type ===" << std::endl;
    
    fixed_list_memory_resource mr(2048);
    dynamic_array<person> people(&mr);
    
    people.push_back(person("Alice", 25, 50000.0));
    people.push_back(person("Bob", 30, 60000.0));
    people.push_back(person("Charlie", 35, 70000.0));
    
    std::cout << "People: " << std::endl;
    for (const auto& p : people) {
        std::cout << "  " << p << std::endl;
    }
    
    people[1].age = 31;
    people[1].salary = 65000.0;
    
    std::cout << "After modifying Bob: " << std::endl;
    for (const auto& p : people) {
        std::cout << "  " << p << std::endl;
    }
}

int main() {
    try {
        demonstrate_with_ints();
        demonstrate_with_complex_type();
        
        std::cout << "\nAll demonstrations completed successfully!" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}