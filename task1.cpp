/**
 * Author: Laraib Fatima
 * Course: CS250 - Data Structures and Algorithms
 * Task 1: Self-Balancing AVL Tree with Top-K Operations
 */

#include <iostream>
#include <cstring>
using namespace std;

struct Node {
    int key;
    int height;
    Node* left;
    Node* right;

    Node(int val) {
        key = val;
        height = 1;
        left = nullptr;
        right = nullptr;
    }
};

class AVLTree {
private:
    Node* root;
    int maxVal(int a, int b) {
        return (a > b) ? a : b;
    }
    int getHeight(Node* node) {
        return (node == nullptr) ? 0 : node->height;
    }
    int getBalance(Node* node) {
        return (node == nullptr) ? 0 : getHeight(node->left) - getHeight(node->right);
    }
    void updateHeight(Node* node) {
        if (node != nullptr) {
            node->height = 1 + maxVal(getHeight(node->left), getHeight(node->right));
        }
    }

    // Right rotation (LL case)
    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;
        x->right = y;
        y->left = T2;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    // Left rotation (RR case)
    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;
        y->left = x;
        x->right = T2;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    // Rebalance node if BF outside [-1, 1]
    Node* rebalance(Node* node) {
        updateHeight(node);
        int balance = getBalance(node);

        // LL Case
        if (balance > 1 && getBalance(node->left) >= 0) {
            return rotateRight(node);
        }
        // RR Case
        if (balance < -1 && getBalance(node->right) <= 0) {
            return rotateLeft(node);
        }
        // LR Case
        if (balance > 1 && getBalance(node->left) < 0) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        // RL Case
        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }

    Node* insertNode(Node* node, int key) {
        if (node == nullptr) {
            return new Node(key);
        }
        if (key < node->key) {
            node->left = insertNode(node->left, key);
        } else if (key > node->key) {
            node->right = insertNode(node->right, key);
        } else {
            cout << "Duplicate value " << key << " ignored.\n";
            return node;
        }
        return rebalance(node);
    }
    Node* getMinNode(Node* node) {
        Node* current = node;
        while (current != nullptr && current->left != nullptr) {
            current = current->left;
        }
        return current;
    }
    Node* deleteNode(Node* node, int key) {
        if (node == nullptr) {
            return nullptr;
        }
        if (key < node->key) {
            node->left = deleteNode(node->left, key);
        } else if (key > node->key) {
            node->right = deleteNode(node->right, key);
        } else {
            // Node with 0 or 1 child
            if (node->left == nullptr || node->right == nullptr) {
                Node* temp = (node->left != nullptr) ? node->left : node->right;
                delete node;
                return temp;
            }
            // Node with 2 children; replace with in-order successor
            Node* temp = getMinNode(node->right);
            node->key = temp->key;
            node->right = deleteNode(node->right, temp->key);
        }
        return rebalance(node);
    }

    // Reverse In-Order for Top-K Maximum
    void collectTopMax(Node* node, int k, int* arr, int& count) {
        if (node == nullptr || count >= k) return;
        collectTopMax(node->right, k, arr, count);
        if (count < k) {
            arr[count++] = node->key;
        }
        collectTopMax(node->left, k, arr, count);
    }

    //In-Order for Top-K Minimum
    void collectTopMin(Node* node, int k, int* arr, int& count) {
        if (node == nullptr || count >= k) return;
        collectTopMin(node->left, k, arr, count);
        if (count < k) {
            arr[count++] = node->key;
        }
        collectTopMin(node->right, k, arr, count);
    }

    // In-Order display with BF
    void printInOrder(Node* node) {
        if (node == nullptr) return;
        printInOrder(node->left);
        cout << node->key << "(BF:" << getBalance(node) << ") ";
        printInOrder(node->right);
    }
    void destroyTree(Node* node) {
        if (node == nullptr) return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

public:
    AVLTree() { root = nullptr; }
    ~AVLTree() { destroyTree(root); }
    void insert(int key) {
        root = insertNode(root, key);
    }
    void remove(int key) {
        root = deleteNode(root, key);
    }
    void display() {
        if (root == nullptr) {
            cout << "[Tree is empty]\n";
            return;
        }
        cout << "Tree (In-Order): ";
        printInOrder(root);
        cout << "\n";
    }

    // Fills dynamic array with top-k elements and returns actual count found
    int getTopK(int k, const char* criterion, int* resultArr) {
        int count = 0;
        if (strcmp(criterion, "min") == 0) {
            collectTopMin(root, k, resultArr, count);
        } else {
            // Works for both max and sum criteria
            collectTopMax(root, k, resultArr, count);
        }
        return count;
    }
};

int main() {
    AVLTree tree;
    int n;
    cout << "Enter number of elements to insert: ";
    cin >> n;
    int* inputs = new int[n];
    cout << "Enter " << n << " elements separated by spaces: ";
    for (int i = 0; i < n; i++) {
        cin >> inputs[i];
    }

    // 1. Insert elements and print tree after each rebalancing
    cout << "\n...Inserting & Rebalancing ...\n";
    for (int i = 0; i < n; i++) {
        tree.insert(inputs[i]);
        cout << "After inserting " << inputs[i] << " -> ";
        tree.display();
    }

    // 2. Query top-k elements
    int k;
    char criterion[10];
    cout << "\nEnter value of k: ";
    cin >> k;
    cout << "Enter criterion (max / min / sum): ";
    cin >> criterion;

    int* topK = new int[k];
    int found = tree.getTopK(k, criterion, topK);

    long long sum = 0;
    cout << "\nTop-" << found << " elements (" << criterion << "): ";
    for (int i = 0; i < found; i++) {
        cout << topK[i] << " ";
        sum += topK[i];
    }
    cout << "\nSum of Top-" << found << " elements: " << sum << "\n";

    // 3. Delete top-k elements and print updated tree after each removal
    cout << "\n...Deleting Top-" << found << " Elements ...\n";
    for (int i = 0; i < found; i++) {
        tree.remove(topK[i]);
        cout << "After deleting " << topK[i] << " -> ";
        tree.display();
    }

    delete[] inputs;
    delete[] topK;
    return 0;
}