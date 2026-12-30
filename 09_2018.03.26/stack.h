#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

template<class T>
class Stack {
public:
    void push(T value) { values_.push_back(std::move(value)); }

    T pop()
    {
        if (values_.empty()) throw std::underflow_error("Empty stack");
        T value = std::move(values_.back());
        values_.pop_back();
        return value;
    }

    std::size_t counter() const { return values_.size(); }
    void clear() { values_.clear(); }

private:
    std::vector<T> values_;
};
