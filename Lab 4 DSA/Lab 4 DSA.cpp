#include <iostream>
#include <algorithm>
#include <vector>
#include <random>
#include <iomanip>

using namespace std;

// Class for nodes for AVL Tree
class TreeNode {
public:
    int data;
    TreeNode* left;
    TreeNode* right;
    int height;
    TreeNode(int value) {
        data = value;
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};

class OrderedBinaryTree {
private:
    TreeNode* root;

    // --- PERFORMANCE COUNTER ---
    long long Comparisons;

    // Hellping functions
    int height(TreeNode* node) {
        if (node == nullptr) return 0;
        return node->height;
    }

    int getBalance(TreeNode* node) {
        if (node == nullptr) return 0;
        return height(node->left) - height(node->right);
    }
    // Rotations
    TreeNode* rightRotate(TreeNode* y) {
        TreeNode* x = y->left;
        TreeNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = 1 + max(height(y->left), height(y->right));
        x->height = 1 + max(height(x->left), height(x->right));
        return x;
    }

    TreeNode* leftRotate(TreeNode* x) {
        TreeNode* y = x->right;
        TreeNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = 1 + max(height(x->left), height(x->right));
        y->height = 1 + max(height(y->left), height(y->right));
        return y;
    }

    TreeNode* insertElement(TreeNode* node, int value) {
        if (node != nullptr) Comparisons++;

        if (node == nullptr) {
            return new TreeNode(value);
        }

        if (value < node->data) {
            node->left = insertElement(node->left, value);
        }
        else if (value > node->data) {
            node->right = insertElement(node->right, value);
        }
        else {
            return node; // Duplicate
        }

        node->height = 1 + max(height(node->left), height(node->right));
        int balance = getBalance(node);

        // Balancing checks (Standard AVL Logic)
        if (balance > 1 && value < node->left->data)
            return rightRotate(node);

        if (balance < -1 && value > node->right->data)
            return leftRotate(node);

        if (balance > 1 && value > node->left->data) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 && value < node->right->data) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    TreeNode* minValueNode(TreeNode* node) {
        TreeNode* current = node;
        while (current && current->left != nullptr) {
            Comparisons++; // Count traversal steps during min search
            current = current->left;
        }
        return current;
    }

    TreeNode* deleteElement(TreeNode* node, int value) {
        // COUNT COMPARISON
        if (node != nullptr) Comparisons++;

        if (node == nullptr) return node;

        if (value < node->data)
            node->left = deleteElement(node->left, value);
        else if (value > node->data)
            node->right = deleteElement(node->right, value);
        else {
            if ((node->left == nullptr) || (node->right == nullptr)) {
                TreeNode* temp = node->left ? node->left : node->right;
                if (temp == nullptr) {
                    temp = node;
                    node = nullptr;
                }
                else {
                    *node = *temp;
                }
                delete temp;
            }
            else {
                TreeNode* temp = minValueNode(node->right);
                node->data = temp->data;
                node->right = deleteElement(node->right, temp->data);
            }
        }

        if (node == nullptr) return node;

        node->height = 1 + max(height(node->left), height(node->right));
        int balance = getBalance(node);

        if (balance > 1 && getBalance(node->left) >= 0)
            return rightRotate(node);

        if (balance > 1 && getBalance(node->left) < 0) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 && getBalance(node->right) <= 0)
            return leftRotate(node);

        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    TreeNode* findElement(TreeNode* node, int value) {
        // COUNT COMPARISON
        if (node != nullptr) Comparisons++;

        if (node == nullptr) return nullptr;
        if (value == node->data) return node;

        if (value < node->data)
            return findElement(node->left, value);
        else
            return findElement(node->right, value);
    }

    void inorderTraversal(TreeNode* node) {
        if (node == nullptr) return;

        inorderTraversal(node->left);

        // COUNT VISIT: We "processed" this node
        Comparisons++;
        // cout << node->data << " "; // Commented out to keep benchmark clean

        inorderTraversal(node->right);
    }

    void freeTree(TreeNode* node) {
        if (!node) return;
        freeTree(node->left);
        freeTree(node->right);
        delete node;
    }

public:
    OrderedBinaryTree() {
        root = nullptr;
        Comparisons = 0;
    }

    ~OrderedBinaryTree() { freeTree(root); }

    void insert(int value) { root = insertElement(root, value); }
    void remove(int value) { root = deleteElement(root, value); }
    bool find(int value) { return findElement(root, value) != nullptr; }

    // Wrapper for traversal measurement
    void traverse() { inorderTraversal(root); }

    // Counter Management
    void resetCount() { Comparisons = 0; }
    long long getCount() { return Comparisons; }
};

// Mesuring the performance
void runBenchmark(int N) {
    OrderedBinaryTree tree;
    vector<int> data(N);

    // Generate Random Data
    random_device rd;
    mt19937 rng(rd());
    uniform_int_distribution<int> dist(1, N * 10);
    for (int i = 0; i < N; i++) data[i] = dist(rng);

    // 1. MEASURE INSERT (Comparisons)
    tree.resetCount();
    for (int x : data) tree.insert(x);
    long long insertOps = tree.getCount();

    // 2. MEASURE FIND (Comparisons)
    // Searching for all N elements
    tree.resetCount();
    for (int x : data) tree.find(x);
    long long findOps = tree.getCount();

    // 3. MEASURE TRAVERSE (Node Visits)
    tree.resetCount();
    tree.traverse();
    long long traverseOps = tree.getCount();

    // 4. MEASURE DELETE (Comparisons)
    // Deleting half the elements
    tree.resetCount();
    for (int i = 0; i < N / 2; i++) tree.remove(data[i]);
    long long deleteOps = tree.getCount();

    // Output Row
    cout << setw(10) << N
        << setw(15) << insertOps
        << setw(15) << findOps
        << setw(15) << traverseOps
        << setw(15) << deleteOps << endl;
}

int main() {
    cout << "=========================================================================\n";
    cout << "                     AVL TREE PERFORMANCE (COMPARISONS)                  \n";
    cout << "=========================================================================\n";
    cout << setw(10) << "Size (N)"
        << setw(15) << "Insert"
        << setw(15) << "Search"
        << setw(15) << "Traverse"
        << setw(15) << "Delete" << endl;
    cout << "-------------------------------------------------------------------------\n";

    // Benchmarking various sizes
    runBenchmark(100);
    runBenchmark(1000);
    runBenchmark(10000);
    runBenchmark(100000);

    cout << "-------------------------------------------------------------------------\n";
    return 0;
}