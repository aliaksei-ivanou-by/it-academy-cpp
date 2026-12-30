#pragma once

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>

class Stack {
    struct Node {
        int value;
        std::unique_ptr<Node> next;
        explicit Node(int number) : value(number) {}
    };

    std::unique_ptr<Node> top_;
    std::size_t count_ = 0;

public:
    Stack() = default;

    Stack(const Stack& source) : Stack()
    {
        // Append at the tail to keep the original pop order.
        auto* tail = &top_;
        for (auto* node = source.top_.get(); node; node = node->next.get()) {
            *tail = std::make_unique<Node>(node->value);
            tail = &(*tail)->next;
            ++count_;
        }
    }

    Stack& operator=(Stack copy)
    {
        top_.swap(copy.top_);
        std::swap(count_, copy.count_);
        return *this;
    }

    ~Stack() { clear(); }

    void push(int value)
    {
        auto node = std::make_unique<Node>(value);
        node->next = std::move(top_);
        top_ = std::move(node);
        ++count_;
    }

    int pop()
    {
        if (!top_) throw std::underflow_error("Empty stack");
        auto node = std::move(top_);
        top_ = std::move(node->next);
        --count_;
        return node->value;
    }

    std::size_t counter() const { return count_; }

    void clear()
    {
        // Detach one node at a time to avoid recursive destruction.
        while (top_) pop();
    }
};
