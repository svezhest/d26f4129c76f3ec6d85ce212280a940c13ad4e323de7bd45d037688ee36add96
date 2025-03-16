#pragma once

#include <cstddef>
#include <iterator>
#include <utility>
namespace cls09 {

template <typename T> class queue {
  public:
    class iterator;
    class const_iterator;

  private:
    struct Node {
        T data;
        Node *next;

        template <typename U>
        Node(U &&value, Node *n = nullptr)
            : data(std::forward<U>(value)), next(n) {}
    };

    Node *head_ = nullptr;
    Node *tail_ = nullptr;
    std::size_t size_ = 0;

    void clear() {
        while (head_) {
            pop();
        }
    }

    void swap(queue &other) noexcept {
        std::swap(head_, other.head_);
        std::swap(tail_, other.tail_);
        std::swap(size_, other.size_);
    }

  public:
    queue() = default;

    ~queue() { clear(); }

    queue(const queue &other) : head_(nullptr), tail_(nullptr), size_(0) {
        Node *new_head = nullptr;
        Node *new_tail = nullptr;
        std::size_t new_size = 0;
        try {
            for (Node *current = other.head_; current != nullptr;
                 current = current->next) {
                Node *new_node = new Node(current->data);
                if (new_tail == nullptr) {
                    new_head = new_node;
                } else {
                    new_tail->next = new_node;
                }
                new_tail = new_node;
                ++new_size;
            }
        } catch (...) {
            while (new_head) {
                Node *to_delete = new_head;
                new_head = new_head->next;
                delete to_delete;
            }
            throw;
        }

        head_ = new_head;
        tail_ = new_tail;
        size_ = new_size;
    }

    queue(queue &&other) noexcept { swap(other); }

    queue &operator=(const queue &other) {
        if (this != &other) {
            queue temp(other);
            swap(temp);
        }
        return *this;
    }

    queue &operator=(queue &&other) noexcept {
        if (this != &other) {
            clear();
            head_ = other.head_;
            tail_ = other.tail_;
            size_ = other.size_;

            other.head_ = nullptr;
            other.tail_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }

    T &front() { return head_->data; }

    const T &front() const { return head_->data; }

    std::size_t size() const { return size_; }

    void push(const T &value) {
        Node *new_node = new Node(value);
        if (tail_) {
            tail_->next = new_node;
        } else {
            head_ = new_node;
        }
        tail_ = new_node;
        ++size_;
    }

    void push(T &&value) {
        Node *new_node = new Node(std::move(value));
        if (tail_) {
            tail_->next = new_node;
        } else {
            head_ = new_node;
        }
        tail_ = new_node;
        ++size_;
    }

    void pop() {
        Node *old_head = head_;
        head_ = head_->next;
        delete old_head;
        --size_;
        if (size_ == 0) {
            tail_ = nullptr;
        }
    }

    iterator begin() { return iterator(head_); }

    iterator end() { return iterator(nullptr); }

    const_iterator begin() const { return const_iterator(head_); }

    const_iterator end() const { return const_iterator(nullptr); }

    const_iterator cbegin() const { return begin(); }

    const_iterator cend() const { return end(); }

    class iterator {
      public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T *;
        using reference = T &;

      private:
        Node *current_;
        friend class const_iterator;
        friend class queue;
        iterator(Node *node) : current_(node) {}

      public:
        iterator() : current_(nullptr) {}

        reference operator*() const { return current_->data; }

        pointer operator->() const { return &current_->data; }

        iterator &operator++() {
            current_ = current_->next;
            return *this;
        }

        iterator operator++(int) {
            iterator tmp = *this;
            current_ = current_->next;
            return tmp;
        }

        friend bool operator==(const iterator &a, const iterator &b) {
            return a.current_ == b.current_;
        }

        friend bool operator!=(const iterator &a, const iterator &b) {
            return a.current_ != b.current_;
        }
    };

    class const_iterator {
      public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T *;
        using reference = const T &;

      private:
        const Node *current_;
        friend class queue;
        const_iterator(const Node *node) : current_(node) {}

      public:
        const_iterator() : current_(nullptr) {}

        const_iterator(const iterator &other) : current_(other.current_) {}

        reference operator*() const { return current_->data; }

        pointer operator->() const { return &current_->data; }

        const_iterator &operator++() {
            current_ = current_->next;
            return *this;
        }

        const_iterator operator++(int) {
            const_iterator tmp = *this;
            current_ = current_->next;
            return tmp;
        }

        friend bool operator==(const const_iterator &a,
                               const const_iterator &b) {
            return a.current_ == b.current_;
        }

        friend bool operator!=(const const_iterator &a,
                               const const_iterator &b) {
            return a.current_ != b.current_;
        }
    };
};

} // namespace cls09
