#include <iostream>
#include <queue>
#include <algorithm>
using namespace std;


class Node {
  public:
    int data;
    Node* left;
    Node* right;

    Node(int d){
      this->data = d;
      this->left = this->right = nullptr;
    }
};

// DFS FUNCTION:
int maxDepthDFS(Node* root) {
    if (root == nullptr) return 0;            

    int leftHeight  = maxDepthDFS(root->left);
    int rightHeight = maxDepthDFS(root->right);

    return 1 + max(leftHeight, rightHeight);           
}

// BFS FUNCTION:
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

// Free Memory
void deleteTree(Node* root) {
    if (root == nullptr) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    Node* root = new Node(1);

    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);

    cout << "DFS: " << maxDepthDFS(root) << endl;
    cout << "BFS: " << maxDepthBFS(root) << endl;

    deleteTree(root);

    return 0;
}