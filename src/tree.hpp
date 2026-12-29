#ifndef TREE_HPP
#define TREE_HPP

#include "node.hpp"

#include <algorithm>
#include <queue>
#include <vector>

// A tree in which every node has up to K children (2 by default).
// Nodes are created with new, and once added they belong to the tree, which deletes them.
template <typename T, int K = 2>
class tree {
public:
    using iterator = typename std::vector<node<T>*>::iterator;

    tree() = default;
    ~tree() { delete_all(root); }

    // A copy would delete the same nodes twice
    tree(const tree&) = delete;
    tree& operator=(const tree&) = delete;

    node<T>* get_root() const { return root; }
    int get_max_children() const { return K; }

    // The add functions return false if the node was not added. Then it still belongs to the caller.
    bool add_root(node<T>* new_root) {
        if (new_root == nullptr || root != nullptr || new_root->get_max_size() > K) return false;
        root = new_root;
        return true;
    }

    bool add_sub_node(node<T>* father, node<T>* child) {
        if (child == nullptr || child->get_max_size() > K) return false;
        if (!contains(root, father) || contains(root, child)) return false;
        return father->add_child(child);
    }

    // Every begin function scans the tree again, so call begin before end.
    // Pre-order, post-order and in-order are defined for binary trees. In other trees they do a DFS scan.
    iterator begin_pre_order() { return begin_dfs_scan(); } // in a binary tree, DFS is the pre-order
    iterator end_pre_order() { return end_dfs_scan(); }

    iterator begin_post_order() {
        if (K != 2) return begin_dfs_scan();
        post_order_vector.clear();
        post_order(root, post_order_vector);
        return post_order_vector.begin();
    }
    iterator end_post_order() { return K != 2 ? end_dfs_scan() : post_order_vector.end(); }

    iterator begin_in_order() {
        if (K != 2) return begin_dfs_scan();
        in_order_vector.clear();
        in_order(root, in_order_vector);
        return in_order_vector.begin();
    }
    iterator end_in_order() { return K != 2 ? end_dfs_scan() : in_order_vector.end(); }

    iterator begin_dfs_scan() {
        dfs_vector.clear();
        dfs(root, dfs_vector);
        return dfs_vector.begin();
    }
    iterator end_dfs_scan() { return dfs_vector.end(); }

    iterator begin_bfs_scan() {
        bfs_vector.clear();
        bfs(root, bfs_vector);
        return bfs_vector.begin();
    }
    iterator end_bfs_scan() { return bfs_vector.end(); }

    // The nodes in the order of a minimum heap: the first one has the smallest value.
    // The tree itself does not change.
    iterator begin_heap() {
        heap_vector.clear();
        dfs(root, heap_vector);
        std::make_heap(heap_vector.begin(), heap_vector.end(), [](const node<T>* left, const node<T>* right) {
            return right->get_value() < left->get_value();
        });
        return heap_vector.begin();
    }
    iterator end_heap() { return heap_vector.end(); }

private:
    node<T>* root = nullptr;

    // The result of the last scan of each kind
    std::vector<node<T>*> post_order_vector, in_order_vector, dfs_vector, bfs_vector, heap_vector;

    static void delete_all(node<T>* current) {
        if (current == nullptr) return;
        for (node<T>* child : current->get_children()) delete_all(child);
        delete current;
    }

    static bool contains(const node<T>* current, const node<T>* wanted) {
        if (current == nullptr) return false;
        if (current == wanted) return true;
        for (const node<T>* child : current->get_children()) {
            if (contains(child, wanted)) return true;
        }
        return false;
    }

    static void dfs(node<T>* current, std::vector<node<T>*>& result) {
        if (current == nullptr) return;
        result.push_back(current);
        for (node<T>* child : current->get_children()) dfs(child, result);
    }

    static void post_order(node<T>* current, std::vector<node<T>*>& result) {
        if (current == nullptr) return;
        for (node<T>* child : current->get_children()) post_order(child, result);
        result.push_back(current);
    }

    static void in_order(node<T>* current, std::vector<node<T>*>& result) {
        if (current == nullptr) return;
        const auto& children = current->get_children();
        if (children.size() > 0) in_order(children[0], result);
        result.push_back(current);
        if (children.size() > 1) in_order(children[1], result);
    }

    static void bfs(node<T>* start, std::vector<node<T>*>& result) {
        if (start == nullptr) return;
        std::queue<node<T>*> waiting;
        waiting.push(start);
        while (!waiting.empty()) {
            node<T>* current = waiting.front();
            waiting.pop();
            result.push_back(current);
            for (node<T>* child : current->get_children()) waiting.push(child);
        }
    }
};

#endif
