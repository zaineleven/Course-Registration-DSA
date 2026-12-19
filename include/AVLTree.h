// AVLTree.h
// Module 3 (Students and registration) - Owner: Zain Abdullah
// Self-balancing binary search tree keyed by an int (the student ID).
// After every insert/remove the heights of the two subtrees of any node
// differ by at most 1, so the height stays O(log n).
//   insert / remove / search ..... O(log n)
//   inorder traversal ............ O(n)
#ifndef AVLTREE_H
#define AVLTREE_H

template <typename T>
class AVLNode {
public:
    int key;
    T data;
    AVLNode<T>* left;
    AVLNode<T>* right;
    int height;

    AVLNode(int k, const T& d) : key(k), data(d), left(nullptr), right(nullptr), height(1) {}
};

template <typename T>
class AVLTree {
private:
    AVLNode<T>* root;
    int count;

    int height(AVLNode<T>* n) const { return n == nullptr ? 0 : n->height; }

    int balanceFactor(AVLNode<T>* n) const {
        return n == nullptr ? 0 : height(n->left) - height(n->right);
    }

    void updateHeight(AVLNode<T>* n) {
        int hl = height(n->left), hr = height(n->right);
        n->height = 1 + (hl > hr ? hl : hr);
    }

    // Right rotation: y's left child x becomes the subtree root,
    // x's right subtree moves across to become y's left subtree.
    //   (y (x A B) C)   ->   (x A (y B C))
    AVLNode<T>* rotateRight(AVLNode<T>* y) {
        AVLNode<T>* x = y->left;
        AVLNode<T>* b = x->right;
        x->right = y;
        y->left = b;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    // Left rotation (mirror of rotateRight):
    //   (x A (y B C))   ->   (y (x A B) C)
    AVLNode<T>* rotateLeft(AVLNode<T>* x) {
        AVLNode<T>* y = x->right;
        AVLNode<T>* b = y->left;
        y->left = x;
        x->right = b;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    // Fixes the four imbalance cases (LL, LR, RR, RL) at node n.
    AVLNode<T>* rebalance(AVLNode<T>* n) {
        updateHeight(n);
        int bf = balanceFactor(n);
        if (bf > 1) {
            if (balanceFactor(n->left) < 0) n->left = rotateLeft(n->left);   // LR
            return rotateRight(n);                                           // LL
        }
        if (bf < -1) {
            if (balanceFactor(n->right) > 0) n->right = rotateRight(n->right); // RL
            return rotateLeft(n);                                              // RR
        }
        return n;
    }

    AVLNode<T>* insertNode(AVLNode<T>* n, int key, const T& data, bool& inserted) {
        if (n == nullptr) {
            inserted = true;
            return new AVLNode<T>(key, data);
        }
        if (key < n->key) n->left = insertNode(n->left, key, data, inserted);
        else if (key > n->key) n->right = insertNode(n->right, key, data, inserted);
        else return n;  // duplicate key: nothing changes
        return rebalance(n);
    }

    AVLNode<T>* removeNode(AVLNode<T>* n, int key, bool& removed) {
        if (n == nullptr) return nullptr;
        if (key < n->key) {
            n->left = removeNode(n->left, key, removed);
        } else if (key > n->key) {
            n->right = removeNode(n->right, key, removed);
        } else {
            removed = true;
            if (n->left == nullptr || n->right == nullptr) {
                AVLNode<T>* child = (n->left != nullptr) ? n->left : n->right;
                delete n;
                return child;  // 0 or 1 child: splice the node out
            }
            // 2 children: copy the in-order successor here, then delete it.
            AVLNode<T>* succ = n->right;
            while (succ->left != nullptr) succ = succ->left;
            n->key = succ->key;
            n->data = succ->data;
            bool dummy = false;
            n->right = removeNode(n->right, succ->key, dummy);
        }
        return rebalance(n);
    }

    template <typename F>
    void inorderNode(AVLNode<T>* n, F& visit) const {
        if (n == nullptr) return;
        inorderNode(n->left, visit);
        visit(n->key, n->data);
        inorderNode(n->right, visit);
    }

    void destroy(AVLNode<T>* n) {
        if (n == nullptr) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    // Checks BST order, stored heights and balance; returns real height or -1.
    int checkNode(AVLNode<T>* n, long long lo, long long hi) const {
        if (n == nullptr) return 0;
        if (n->key <= lo || n->key >= hi) return -1;
        int hl = checkNode(n->left, lo, n->key);
        int hr = checkNode(n->right, n->key, hi);
        if (hl < 0 || hr < 0) return -1;
        int diff = hl - hr;
        if (diff > 1 || diff < -1) return -1;
        int h = 1 + (hl > hr ? hl : hr);
        return h == n->height ? h : -1;
    }

public:
    AVLTree() : root(nullptr), count(0) {}
    AVLTree(const AVLTree<T>&) = delete;
    AVLTree<T>& operator=(const AVLTree<T>&) = delete;
    ~AVLTree() { destroy(root); }

    // Returns false if the key already exists.
    bool insert(int key, const T& data) {
        bool inserted = false;
        root = insertNode(root, key, data, inserted);
        if (inserted) count++;
        return inserted;
    }

    bool remove(int key) {
        bool removed = false;
        root = removeNode(root, key, removed);
        if (removed) count--;
        return removed;
    }

    // Iterative search. Pointer to the data, or nullptr.
    T* search(int key) const {
        AVLNode<T>* n = root;
        while (n != nullptr) {
            if (key < n->key) n = n->left;
            else if (key > n->key) n = n->right;
            else return &n->data;
        }
        return nullptr;
    }

    bool contains(int key) const { return search(key) != nullptr; }

    // Calls visit(key, data) in ascending key order.
    template <typename F>
    void inorder(F visit) const { inorderNode(root, visit); }

    int size() const { return count; }
    bool isEmpty() const { return count == 0; }
    int getHeight() const { return height(root); }
    int rootKey() const { return root == nullptr ? -1 : root->key; }
    bool isValid() const { return checkNode(root, -2147483649LL, 2147483648LL) >= 0; }

    void clear() {
        destroy(root);
        root = nullptr;
        count = 0;
    }
};

#endif
