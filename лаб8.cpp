#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <cmath>
#include <stdexcept>
#include <algorithm>
#include <cassert>

template <typename T>
class Stack {
private:
    T* data_;
    size_t size_;
    size_t capacity_;

    void reallocate(size_t new_capacity) {
        T* new_data = (new_capacity > 0) ? new T[new_capacity] : nullptr;
        for (size_t i = 0; i < size_; ++i) {
            new_data[i] = data_[i];
        }
        delete[] data_;
        data_ = new_data;
        capacity_ = new_capacity;
    }

public:
    explicit Stack(size_t initial_capacity = 8)
        : data_(initial_capacity > 0 ? new T[initial_capacity] : nullptr),
          size_(0),
          capacity_(initial_capacity) {}

    Stack(const Stack& other)
        : data_(other.capacity_ > 0 ? new T[other.capacity_] : nullptr),
          size_(other.size_),
          capacity_(other.capacity_) {
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    ~Stack() {
        delete[] data_;
    }

    
    Stack& operator=(const Stack& other) {
        if (this == &other) {
            return *this;
        }
        T* new_data = (other.capacity_ > 0) ? new T[other.capacity_] : nullptr;
        for (size_t i = 0; i < other.size_; ++i) {
            new_data[i] = other.data_[i];
        }
        delete[] data_;
        data_ = new_data
        size_ = other.size_;
        capacity_ = other.capacity_;
        return *this;
    }

    
    void push(const T& value) {
        if (size_ == capacity_) {
            size_t new_cap = (capacity_ == 0) ? 4 : capacity_ * 2;
            reallocate(new_cap);
        }
        data_[size_++] = value;
    }

    T pop() {
        if (empty()) {
            throw std::underflow_error("Стек пуст: невозможно извлечь элемент");
        }
        return data_[--size_];
    }

    T& top() {
        if (empty()) {
            throw std::underflow_error("Стек пуст: нет верхнего элемента");
        }
        return data_[size_ - 1];
    }

    const T& top() const {
        if (empty()) {
            throw std::underflow_error("Стек пуст: нет верхнего элемента");
        }
        return data_[size_ - 1];
    }

    bool empty() const {
        return size_ == 0;
    }

    size_t size() const {
        return size_;
    }

    size_t capacity() const {
        return capacity_;
    }

    void clear() {
        size_ = 0;
    }

    
    Stack& operator<<(const T& value) {
        push(value);
        return *this;
    }

   
    Stack& operator>>(T& out_value) {
        out_value = pop();
        return *this;
    }

    
    T& operator[](size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Индекс выходит за пределы стека");
        }
        return data_[index];
    }

    const T& operator[](size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Индекс выходит за пределы стека");
        }
        return data_[index];
    }

    
    bool operator==(const Stack& other) const {
        if (size_ != other.size_) {
            return false;
        }
        for (size_t i = 0; i < size_; ++i) {
            if (!(data_[i] == other.data_[i])) {
                return false;
            }
        }
        return true;
    }

    bool operator!=(const Stack& other) const {
        return !(*this == other);
    }

    bool operator<(const Stack& other) const {
        size_t min_size = std::min(size_, other.size_);
        for (size_t i = 0; i < min_size; ++i) {
            if (data_[i] < other.data_[i]) {
                return true;
            }
            if (other.data_[i] < data_[i]) {
                return false;
            }
        }
        return size_ < other.size_;
    }
};//допишу до конца недели