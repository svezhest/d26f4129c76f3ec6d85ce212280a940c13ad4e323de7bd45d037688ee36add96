#pragma once
#include <cstddef>
#include <memory>
#include <utility>

namespace exam {

template <typename T, typename Compare = std::less<T>> class set {
  public:
    using key_type = T;
    using value_type = T;
    using size_type = std::size_t;
    using key_compare = Compare;

    class element;

  private:
    struct Node {
        value_type value_;
        std::unique_ptr<Node> left_;
        std::unique_ptr<Node> right_;
        Node *parent_;

        explicit Node(const value_type &val, Node *parent = nullptr)
            : value_(val), left_(nullptr), right_(nullptr), parent_(parent) {}
        explicit Node(value_type &&val, Node *parent = nullptr)
            : value_(std::move(val)), left_(nullptr), right_(nullptr),
              parent_(parent) {}
    };

    std::unique_ptr<Node> root_;
    size_type size_;
    Compare comp_;

  public:
    set() : root_(nullptr), size_(0) {}

    explicit set(const Compare &c) : root_(nullptr), size_(0), comp_(c) {}

    set(const set &other)
        : root_(copy_subtree(other.root_.get(), nullptr)), size_(other.size_),
          comp_(other.comp_) {}

    set &operator=(const set &other) {
        if (this != &other) {
            set temp(other);
            swap(temp);
        }
        return *this;
    }

    set(set &&other) noexcept(std::is_nothrow_move_constructible_v<Compare>)
        : root_(std::move(other.root_)), size_(other.size_),
          comp_(std::move(other.comp_)) {
        other.size_ = 0;
    }

    set &operator=(set &&other) noexcept(std::is_nothrow_move_assignable_v<Compare>) {
        if (this != &other) {
            swap(other);
            other.clear();
        }
        return *this;
    }

    ~set() = default;

    bool empty() const noexcept { return size_ == 0; }

    size_type size() const noexcept { return size_; }

    void clear() noexcept {
        root_.reset();
        size_ = 0;
    }

    void swap(set &other) noexcept {
        root_.swap(other.root_);
        std::swap(size_, other.size_);
        std::swap(comp_, other.comp_);
    }

  private:
    static std::unique_ptr<Node> copy_subtree(const Node *node,
                                              Node *parent = nullptr) {
        if (!node) {
            return nullptr;
        }
        auto new_node = std::make_unique<Node>(node->value_, parent);
        new_node->left_ = copy_subtree(node->left_.get(), new_node.get());
        new_node->right_ = copy_subtree(node->right_.get(), new_node.get());
        return new_node;
    }

  public:
    class element {
        Node *node_;

      public:
        using value_type = T;
        using reference = const T &;
        using const_reference = const T &;
        using pointer = const T *;
        using const_pointer = const T *;

        explicit element(Node *node = nullptr) : node_(node) {}

        const value_type &operator*() const { return node_->value_; }

        const value_type *operator->() const { return &node_->value_; }

        bool operator==(const element &other) const {
            return node_ == other.node_;
        }

        bool operator!=(const element &other) const {
            return node_ != other.node_;
        }

        Node *get_node() const { return node_; }

        element &operator++() {
            if (!node_) {
                return *this;
            }
            if (node_->right_) {
                node_ = node_->right_.get();
                while (node_->left_) {
                    node_ = node_->left_.get();
                }
            } else {
                Node *parent = node_->parent_;
                while (parent && node_ == parent->right_.get()) {
                    node_ = parent;
                    parent = parent->parent_;
                }
                node_ = parent;
            }
            return *this;
        }

        element operator++(int) {
            element temp = *this;
            ++(*this);
            return temp;
        }
    };

    element end() const noexcept { return element(nullptr); }

    element begin() const noexcept {
        if (!root_) {
            return end();
        }
        Node *current = root_.get();
        while (current->left_) {
            current = current->left_.get();
        }
        return element(current);
    }

    element find(const key_type &key) const {
        auto [node, _] = find_node(key);
        return node ? element(node) : end();
    }

    std::pair<element, bool> insert(const value_type &value) {
        return insert_impl(value);
    }

    std::pair<element, bool> insert(value_type &&value) {
        return insert_impl(std::move(value));
    }

    bool erase(const key_type &key) {
        auto [node, parent] = find_node(key);
        if (!node) {
            return false;
        }
        erase_node(node, parent);
        --size_;
        return true;
    }

    element erase(const element &pos) {
        if (pos == end()) {
            return end();
        }
        Node *node = pos.get_node();
        Node *parent = node->parent_;
        Node *next = find_successor(node);
        erase_node(node, parent);
        --size_;
        return element(next);
    }

  private:
    std::pair<Node *, Node *> find_node(const key_type &key) const {
        Node *current = root_.get();
        Node *parent = nullptr;
        while (current) {
            if (comp_(key, current->value_)) {
                parent = current;
                current = current->left_.get();
            } else if (comp_(current->value_, key)) {
                parent = current;
                current = current->right_.get();
            } else {
                return {current, parent};
            }
        }
        return {nullptr, nullptr};
    }

    static Node *find_successor(Node *node) {
        if (node->right_) {
            node = node->right_.get();
            while (node->left_) {
                node = node->left_.get();
            }
            return node;
        }
        Node *parent = node->parent_;
        while (parent && node == parent->right_.get()) {
            node = parent;
            parent = parent->parent_;
        }
        return parent;
    }

    void erase_node(Node *node, Node *parent) {
        if (node->left_ && node->right_) {
            Node *successor = node->right_.get();
            Node *successor_parent = node;
            while (successor->left_) {
                successor_parent = successor;
                successor = successor->left_.get();
            }
            node->value_ = std::move(successor->value_);
            erase_node(successor, successor_parent);
            return;
        }

        std::unique_ptr<Node> &child_ref =
            node->left_ ? node->left_ : node->right_;

        if (child_ref) {
            child_ref->parent_ = parent;
        }

        if (!parent) {
            root_ = std::move(child_ref);
        } else if (parent->left_.get() == node) {
            parent->left_ = std::move(child_ref);
        } else {
            parent->right_ = std::move(child_ref);
        }
    }

    template <typename ValueType>
    std::pair<element, bool> insert_impl(ValueType &&value) {
        Node *parent = nullptr;
        std::unique_ptr<Node> *current = &root_;
        while (*current) {
            parent = current->get();
            if (comp_(value, (*current)->value_)) {
                current = &(*current)->left_;
            } else if (comp_((*current)->value_, value)) {
                current = &(*current)->right_;
            } else {
                return {element(current->get()), false};
            }
        }

        *current =
            std::make_unique<Node>(std::forward<ValueType>(value), parent);
        ++size_;
        return {element(current->get()), true};
    }
};

template <typename T, typename Compare>
void swap(set<T, Compare> &lhs, set<T, Compare> &rhs) {
    lhs.swap(rhs);
}

} // namespace exam
