# Binary Tree Maximum Depth (C++)

Two ways to compute the **maximum depth (height)** of a binary tree in C++, measured by the number of **nodes** on the longest path from the root down to a leaf.

| Approach  | Technique                               | Function      |
| --------- | --------------------------------------- | ------------- |
| Recursive | Depth-First Search (DFS)                | `maxDepthDFS` |
| Iterative | Breadth-First Search (BFS) with a queue | `maxDepthBFS` |

## Definition

- Empty tree: depth = `0`
- Single node: depth = `1`

Example tree used in `main`:

```
        1
       / \
      2   3
     / \
    4   5
```

The longest path is `1 -> 2 -> 4` (3 nodes), so the maximum depth is **3**.

## How It Works

### Recursive (DFS)

The height of a tree is `1` (the current node) plus the height of its taller subtree.

```cpp
int maxDepthDFS(Node* root) {
    if (root == nullptr) return 0;
    int leftHeight  = maxDepthDFS(root->left);
    int rightHeight = maxDepthDFS(root->right);
    return 1 + max(leftHeight, rightHeight);
}
```

### Iterative (BFS)

The tree is traversed level by level with a queue. The number of nodes in the current level (`levelSize`) is saved before the inner loop, so each finished level adds exactly `1` to the depth.

```cpp
int maxDepthBFS(Node* root) {
    if (root == nullptr) return 0;
    queue<Node*> q;
    q.push(root);
    int depth = 0;
    while (!q.empty()) {
        int levelSize = q.size();
        for (int i = 0; i < levelSize; i++) {
            Node* cur = q.front();
            q.pop();
            if (cur->left)  q.push(cur->left);
            if (cur->right) q.push(cur->right);
        }
        depth++;
    }
    return depth;
}
```

### Memory cleanup

`deleteTree` frees every node using post-order traversal (left, right, then the node itself), so no memory is leaked.

## Project Structure

```
.
├── main.cpp     # Node class, DFS, BFS, deleteTree, and main()
└── README.md
```

## Build and Run

Requires any C++11 (or newer) compiler.

```bash
g++ main.cpp -o tree
./tree
```

Output:

```
DFS: 3
BFS: 3
```

Both approaches must always return the same value.

## Complexity

|     | Time | Space                                   |
| --- | ---- | --------------------------------------- |
| DFS | O(n) | O(h), recursion stack (h = tree height) |
| BFS | O(n) | O(w), queue size (w = widest level)     |

Every node is visited exactly once in both approaches.

## Concepts Practiced

- Binary trees and recursion
- DFS vs. BFS traversal
- Level-order traversal with `std::queue`
- Dynamic memory management with `new` / `delete`
