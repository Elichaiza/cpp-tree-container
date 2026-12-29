#ifndef NODE_HPP
#define NODE_HPP

#include <cstddef>
#include <utility>
#include <vector>

// A value with a limited number of children. The node does not own its children: the tree deletes them.
template <typename T>
class node {
public:
    explicit node(T value, int max_size = 2) : value(std::move(value)), max_size(max_size) {}

    const T& get_value() const { return value; }
    int get_max_size() const { return max_size; }
    const std::vector<node*>& get_children() const { return children; }

    // Returns false if there is no room for another child
    bool add_child(node* child) {
        if (child == nullptr || static_cast<int>(children.size()) >= max_size) return false;
        children.push_back(child);
        return true;
    }

private:
    T value;
    int max_size;
    std::vector<node*> children;
};

#endif
