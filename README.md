# Tree container with a graphical view

A C++ tree that holds any type of value, walks over it in six different orders, and draws it on the screen.

![A tree of complex numbers drawn by the program](docs/tree.png)

**Built with:** C++17 templates, STL iterators, SFML, doctest, Make, GitHub Actions

**What it does**

- Stores numbers, text or your own class, with two children per node or more
- Walks the tree in pre-order, in-order, post-order, BFS, DFS and minimum-heap order
- Draws the tree in a window, with every father centered above his children
- Includes a complex number class with full arithmetic, used as an example of a custom type

*I wrote the original version as a university assignment in Systems Programming 2 at Ariel University. This is a corrected version with a new drawing layout and new tests.*

## How it works

`tree` owns the nodes and deletes them at the end. Each scan collects pointers to the nodes in its own order, and returns ordinary iterators over them. The drawing is in a separate class, so the tree itself does not need a graphics library.

```mermaid
flowchart LR
    V[Any type of value] --> N[node]
    N --> T[tree]
    T -->|scans| I[Iterators]
    T -->|tree_view| W[Window]
```

## Technical details

### Example

```cpp
#include "tree.hpp"

tree<double> numbers;                 // tree<double, 3> allows three children
auto* root = new node<double>(1.1);
numbers.add_root(root);
numbers.add_sub_node(root, new node<double>(1.2));

auto begin = numbers.begin_in_order();
for (auto it = begin; it != numbers.end_in_order(); ++it) {
    std::cout << (*it)->get_value() << ' ';   // 1.2 1.1
}
```

### Scans

| Functions | Order |
| --- | --- |
| `begin_pre_order` | Father, then children |
| `begin_in_order` | Left child, father, right child |
| `begin_post_order` | Children, then father |
| `begin_bfs_scan` | Level by level |
| `begin_dfs_scan` | Each branch to its end |
| `begin_heap` | A minimum heap: the smallest value is first |

Each one has a matching `end` function. Pre-order, in-order and post-order are defined for binary trees. In a tree with more children, they do a DFS scan.

### Run

The tests need `make` and a C++17 compiler. The demo also needs SFML 2 or 3 (`sudo apt install libsfml-dev`) and a screen.

```
make test   # builds and runs the tests
make        # builds and runs the demo; close the first window to see the second
```

### Limits

- `begin` runs the scan, so it has to be called before `end`, and again after the tree changes.
- Nodes are created with `new`. If an add function returns `false`, the node was not added and the caller has to delete it.
- Nodes cannot be removed from the tree.

The font is [Fira Sans](https://github.com/mozilla/Fira), under the SIL Open Font License. [doctest](https://github.com/doctest/doctest) is included under the MIT license.
