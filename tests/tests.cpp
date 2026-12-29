#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "complex_number.hpp"
#include "tree.hpp"

#include <algorithm>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace {

template <typename Iterator>
std::vector<int> values(Iterator begin, Iterator end) {
    std::vector<int> result;
    for (Iterator it = begin; it != end; ++it) result.push_back((*it)->get_value());
    return result;
}

// Runs a begin function and then its end function, and collects the values between them
#define SCAN(tree, kind) ([&] { auto begin = (tree).begin_##kind(); return values(begin, (tree).end_##kind()); }())

// 1 has the children 2 and 3, 2 has the children 4 and 5, and 3 has the child 6
void fill(tree<int>& t) {
    auto *n1 = new node<int>(1), *n2 = new node<int>(2), *n3 = new node<int>(3);
    REQUIRE(t.add_root(n1));
    REQUIRE(t.add_sub_node(n1, n2));
    REQUIRE(t.add_sub_node(n1, n3));
    REQUIRE(t.add_sub_node(n2, new node<int>(4)));
    REQUIRE(t.add_sub_node(n2, new node<int>(5)));
    REQUIRE(t.add_sub_node(n3, new node<int>(6)));
}

} // namespace

TEST_CASE("A node accepts children up to its limit") {
    node<int> father(1, 2), first(2), second(3), third(4);
    CHECK(father.get_children().empty());
    CHECK(father.add_child(&first));
    CHECK(father.add_child(&second));
    CHECK_FALSE(father.add_child(&third));
    CHECK_FALSE(node<int>(1).add_child(nullptr));
    REQUIRE(father.get_children().size() == 2);
    CHECK(father.get_children()[1]->get_value() == 3);
}

TEST_CASE("Scans of a binary tree") {
    tree<int> t;
    fill(t);
    CHECK(SCAN(t, pre_order) == std::vector<int>{1, 2, 4, 5, 3, 6});
    CHECK(SCAN(t, in_order) == std::vector<int>{4, 2, 5, 1, 6, 3});
    CHECK(SCAN(t, post_order) == std::vector<int>{4, 5, 2, 6, 3, 1});
    CHECK(SCAN(t, bfs_scan) == std::vector<int>{1, 2, 3, 4, 5, 6});
    CHECK(SCAN(t, dfs_scan) == std::vector<int>{1, 2, 4, 5, 3, 6});
    CHECK(SCAN(t, bfs_scan) == std::vector<int>{1, 2, 3, 4, 5, 6}); // a second scan does not add to the first
}

TEST_CASE("In a tree with three children, the binary orders do a DFS scan") {
    tree<int, 3> t;
    auto *root = new node<int>(1, 3), *child = new node<int>(2, 3);
    REQUIRE(t.add_root(root));
    REQUIRE(t.add_sub_node(root, child));
    REQUIRE(t.add_sub_node(root, new node<int>(3, 3)));
    REQUIRE(t.add_sub_node(root, new node<int>(4, 3)));
    REQUIRE(t.add_sub_node(child, new node<int>(5, 3)));
    const std::vector<int> dfs = {1, 2, 5, 3, 4};
    CHECK(SCAN(t, dfs_scan) == dfs);
    CHECK(SCAN(t, pre_order) == dfs);
    CHECK(SCAN(t, in_order) == dfs);
    CHECK(SCAN(t, post_order) == dfs);
}

TEST_CASE("The heap scan is a minimum heap with all the values") {
    tree<int> t;
    auto *root = new node<int>(9), *child = new node<int>(4);
    REQUIRE(t.add_root(root));
    REQUIRE(t.add_sub_node(root, child));
    REQUIRE(t.add_sub_node(root, new node<int>(7)));
    REQUIRE(t.add_sub_node(child, new node<int>(1)));
    std::vector<int> heap = SCAN(t, heap);
    for (std::size_t i = 1; i < heap.size(); ++i) CHECK(heap[(i - 1) / 2] <= heap[i]);
    std::sort(heap.begin(), heap.end());
    CHECK(heap == std::vector<int>{1, 4, 7, 9});
    CHECK(t.get_root()->get_value() == 9);
}

TEST_CASE("An empty tree has empty scans") {
    tree<int> t;
    CHECK(t.get_root() == nullptr);
    CHECK(SCAN(t, pre_order).empty());
    CHECK(SCAN(t, in_order).empty());
    CHECK(SCAN(t, post_order).empty());
    CHECK(SCAN(t, bfs_scan).empty());
    CHECK(SCAN(t, heap).empty());
}

TEST_CASE("Nodes that cannot be added are refused") {
    tree<int> t;
    auto extra = std::make_unique<node<int>>(7); // refused every time, so the test deletes it
    CHECK_FALSE(t.add_sub_node(nullptr, extra.get())); // no root yet
    fill(t);
    node<int>* root = t.get_root();
    CHECK_FALSE(t.add_root(extra.get()));
    CHECK_FALSE(t.add_root(nullptr));
    CHECK_FALSE(t.add_sub_node(root, extra.get()));              // the root is full
    CHECK_FALSE(t.add_sub_node(extra.get(), extra.get()));       // the father is not in the tree
    CHECK_FALSE(t.add_sub_node(root->get_children()[1], root));  // this would close a circle
    node<int> wide(8, 3);
    CHECK_FALSE(t.add_sub_node(root->get_children()[1], &wide)); // more children than the tree allows
}

TEST_CASE("Trees of text and of complex numbers") {
    tree<std::string> words;
    REQUIRE(words.add_root(new node<std::string>("root")));
    CHECK((*words.begin_bfs_scan())->get_value() == "root");

    tree<complex_number> numbers;
    auto* root = new node<complex_number>({3, 4});
    REQUIRE(numbers.add_root(root));
    REQUIRE(numbers.add_sub_node(root, new node<complex_number>({0, 1})));
    CHECK((*numbers.begin_heap())->get_value() == complex_number(0, 1));
}

TEST_CASE("Complex numbers") {
    const complex_number a(3, 4), b(1, 2);
    CHECK(a.magnitude() == doctest::Approx(5));
    CHECK(a + b == complex_number(4, 6));
    CHECK(a - b == complex_number(2, 2));
    CHECK(a * b == complex_number(-5, 10));
    CHECK((a / b).get_real() == doctest::Approx(2.2));
    CHECK((a / b).get_imaginary() == doctest::Approx(-0.4));
    CHECK(-a == complex_number(-3, -4));
    CHECK(a != b);
    CHECK(b < a);
    CHECK(a >= b);

    complex_number c = a;
    c *= b;
    CHECK(c == a * b);
    c = a;
    c /= c;
    CHECK(c == complex_number(1, 0));

    std::ostringstream out;
    out << a << ' ' << -a;
    CHECK(out.str() == "3+4i -3-4i");
}
