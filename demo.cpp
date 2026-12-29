#include "complex_number.hpp"
#include "tree.hpp"
#include "tree_view.hpp"

#include <exception>
#include <iostream>
#include <string>

template <typename Iterator>
void print(const std::string& name, Iterator begin, Iterator end) {
    std::cout << name << ':';
    for (Iterator it = begin; it != end; ++it) std::cout << ' ' << (*it)->get_value();
    std::cout << std::endl;
}

int main() {
    // Begin and end are taken in separate lines, because begin has to run first
    tree<double> numbers;
    auto* root = new node<double>(1.1);
    auto* left = new node<double>(1.2);
    auto* right = new node<double>(1.3);
    numbers.add_root(root);
    numbers.add_sub_node(root, left);
    numbers.add_sub_node(root, right);
    numbers.add_sub_node(left, new node<double>(1.4));
    numbers.add_sub_node(left, new node<double>(1.5));
    numbers.add_sub_node(right, new node<double>(1.6));

    auto begin = numbers.begin_pre_order();
    print("Pre-order", begin, numbers.end_pre_order());
    begin = numbers.begin_in_order();
    print("In-order", begin, numbers.end_in_order());
    begin = numbers.begin_post_order();
    print("Post-order", begin, numbers.end_post_order());
    begin = numbers.begin_bfs_scan();
    print("BFS", begin, numbers.end_bfs_scan());

    tree<complex_number, 3> complex_tree;
    auto* complex_root = new node<complex_number>({1, 1}, 3);
    auto* first = new node<complex_number>({1.5, 2.2}, 3);
    complex_tree.add_root(complex_root);
    complex_tree.add_sub_node(complex_root, first);
    complex_tree.add_sub_node(complex_root, new node<complex_number>({2.3, -3.1}, 3));
    complex_tree.add_sub_node(complex_root, new node<complex_number>({3.4, 2.8}, 3));
    complex_tree.add_sub_node(first, new node<complex_number>({3.6, 4.7}, 3));
    complex_tree.add_sub_node(first, new node<complex_number>({4.1, 3.4}, 3));
    complex_tree.add_sub_node(first, new node<complex_number>({4.9, 4.9}, 3));

    try {
        tree_view(numbers).show("Binary tree");
        tree_view(complex_tree).show("Tree of complex numbers");
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
