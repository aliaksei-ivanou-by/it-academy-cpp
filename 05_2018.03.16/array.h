#pragma once

#include <algorithm>
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>

class Array {
public:
    explicit Array(std::size_t size) : size_(size), data_(std::make_unique<int[]>(size)) {}

    Array(const Array& other) : Array(other.size_)
    {
        std::copy_n(other.data_.get(), size_, data_.get());
    }

    Array& operator=(Array other)
    {
        std::swap(size_, other.size_);
        data_.swap(other.data_);
        return *this;
    }

    int& operator[](std::size_t index)
    {
        if (index >= size_) throw std::out_of_range("Array index out of range");
        return data_[index];
    }

private:
    std::size_t size_;
    std::unique_ptr<int[]> data_;
};
