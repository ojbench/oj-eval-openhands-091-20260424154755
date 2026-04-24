#ifndef ESET_HPP
#define ESET_HPP

#include <cstddef>
#include <utility>
#include <functional>

template<class Key, class Compare = std::less<Key>>
class ESet {
private:
    enum Color { RED, BLACK };
    
    struct Node {
        Key key;
        Color color;
        Node *left, *right, *parent;
        size_t size;
        
        Node(const Key& k) : key(k), color(RED), left(nullptr), right(nullptr), parent(nullptr), size(1) {}
    };
    
    Node* root;
    Compare comp;
    size_t tree_size;
    
    void updateSize(Node* node) {
        if (node) {
            node->size = 1;
            if (node->left) node->size += node->left->size;
            if (node->right) node->size += node->right->size;
        }
    }
    
    void rotateLeft(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        if (y->left) y->left->parent = x;
        y->parent = x->parent;
        if (!x->parent) root = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
        updateSize(x);
        updateSize(y);
    }
    
    void rotateRight(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        if (x->right) x->right->parent = y;
        x->parent = y->parent;
        if (!y->parent) root = x;
        else if (y == y->parent->left) y->parent->left = x;
        else y->parent->right = x;
        x->right = y;
        y->parent = x;
        updateSize(y);
        updateSize(x);
    }
    
    void fixInsert(Node* z) {
        while (z->parent && z->parent->color == RED) {
            if (z->parent == z->parent->parent->left) {
                Node* y = z->parent->parent->right;
                if (y && y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->right) {
                        z = z->parent;
                        rotateLeft(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rotateRight(z->parent->parent);
                }
            } else {
                Node* y = z->parent->parent->left;
                if (y && y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rotateRight(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rotateLeft(z->parent->parent);
                }
            }
        }
        root->color = BLACK;
    }
    
    void transplant(Node* u, Node* v) {
        if (!u->parent) root = v;
        else if (u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;
        if (v) v->parent = u->parent;
    }
    
    Node* minimum(Node* node) const {
        while (node->left) node = node->left;
        return node;
    }
    
    Node* maximum(Node* node) const {
        while (node->right) node = node->right;
        return node;
    }
    
    void fixDelete(Node* x, Node* xParent) {
        while (x != root && (!x || x->color == BLACK)) {
            if (x == xParent->left) {
                Node* w = xParent->right;
                if (w->color == RED) {
                    w->color = BLACK;
                    xParent->color = RED;
                    rotateLeft(xParent);
                    w = xParent->right;
                }
                if ((!w->left || w->left->color == BLACK) && (!w->right || w->right->color == BLACK)) {
                    w->color = RED;
                    x = xParent;
                    xParent = x->parent;
                } else {
                    if (!w->right || w->right->color == BLACK) {
                        if (w->left) w->left->color = BLACK;
                        w->color = RED;
                        rotateRight(w);
                        w = xParent->right;
                    }
                    w->color = xParent->color;
                    xParent->color = BLACK;
                    if (w->right) w->right->color = BLACK;
                    rotateLeft(xParent);
                    x = root;
                    xParent = nullptr;
                }
            } else {
                Node* w = xParent->left;
                if (w->color == RED) {
                    w->color = BLACK;
                    xParent->color = RED;
                    rotateRight(xParent);
                    w = xParent->left;
                }
                if ((!w->right || w->right->color == BLACK) && (!w->left || w->left->color == BLACK)) {
                    w->color = RED;
                    x = xParent;
                    xParent = x->parent;
                } else {
                    if (!w->left || w->left->color == BLACK) {
                        if (w->right) w->right->color = BLACK;
                        w->color = RED;
                        rotateLeft(w);
                        w = xParent->left;
                    }
                    w->color = xParent->color;
                    xParent->color = BLACK;
                    if (w->left) w->left->color = BLACK;
                    rotateRight(xParent);
                    x = root;
                    xParent = nullptr;
                }
            }
        }
        if (x) x->color = BLACK;
    }
    
    Node* findNode(const Key& key) const {
        Node* curr = root;
        while (curr) {
            if (comp(key, curr->key)) curr = curr->left;
            else if (comp(curr->key, key)) curr = curr->right;
            else return curr;
        }
        return nullptr;
    }
    
    Node* copyTree(Node* node, Node* parent) {
        if (!node) return nullptr;
        Node* newNode = new Node(node->key);
        newNode->color = node->color;
        newNode->size = node->size;
        newNode->parent = parent;
        newNode->left = copyTree(node->left, newNode);
        newNode->right = copyTree(node->right, newNode);
        return newNode;
    }
    
    void destroyTree(Node* node) {
        if (!node) return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

public:
    class iterator {
    private:
        Node* node;
        const ESet* tree;
        
    public:
        iterator(Node* n = nullptr, const ESet* t = nullptr) : node(n), tree(t) {}
        
        const Key& operator*() const { return node->key; }
        
        iterator& operator++() {
            if (!node) return *this;
            if (node->right) {
                node = node->right;
                while (node->left) node = node->left;
            } else {
                Node* p = node->parent;
                while (p && node == p->right) {
                    node = p;
                    p = p->parent;
                }
                node = p;
            }
            return *this;
        }
        
        iterator operator++(int) {
            iterator tmp = *this;
            ++(*this);
            return tmp;
        }
        
        iterator& operator--() {
            if (!node) {
                if (tree && tree->root) {
                    node = tree->root;
                    while (node->right) node = node->right;
                }
                return *this;
            }
            if (node->left) {
                node = node->left;
                while (node->right) node = node->right;
            } else {
                Node* orig = node;
                Node* p = node->parent;
                while (p && node == p->left) {
                    node = p;
                    p = p->parent;
                }
                // After loop: node is an ancestor, p is its parent
                // If p is null, we're at minimum (no predecessor)
                // If p is not null, node is p's right child, so p is the predecessor
                node = p ? p : orig;
            }
            return *this;
        }
        
        iterator operator--(int) {
            iterator tmp = *this;
            --(*this);
            return tmp;
        }
        
        bool operator==(const iterator& other) const { return node == other.node; }
        bool operator!=(const iterator& other) const { return node != other.node; }
        
        friend class ESet;
    };
    
    ESet() : root(nullptr), tree_size(0) {}
    
    ~ESet() { destroyTree(root); }
    
    ESet(const ESet& other) : root(nullptr), tree_size(other.tree_size) {
        root = copyTree(other.root, nullptr);
    }
    
    ESet& operator=(const ESet& other) {
        if (this != &other) {
            destroyTree(root);
            root = copyTree(other.root, nullptr);
            tree_size = other.tree_size;
        }
        return *this;
    }
    
    ESet(ESet&& other) noexcept : root(other.root), tree_size(other.tree_size) {
        other.root = nullptr;
        other.tree_size = 0;
    }
    
    ESet& operator=(ESet&& other) noexcept {
        if (this != &other) {
            destroyTree(root);
            root = other.root;
            tree_size = other.tree_size;
            other.root = nullptr;
            other.tree_size = 0;
        }
        return *this;
    }
    
    template<class... Args>
    std::pair<iterator, bool> emplace(Args&&... args) {
        Key key(std::forward<Args>(args)...);
        
        Node* parent = nullptr;
        Node* curr = root;
        
        while (curr) {
            parent = curr;
            if (comp(key, curr->key)) curr = curr->left;
            else if (comp(curr->key, key)) curr = curr->right;
            else return {iterator(curr, this), false};
        }
        
        Node* newNode = new Node(key);
        newNode->parent = parent;
        
        if (!parent) root = newNode;
        else if (comp(key, parent->key)) parent->left = newNode;
        else parent->right = newNode;
        
        tree_size++;
        
        Node* p = parent;
        while (p) {
            updateSize(p);
            p = p->parent;
        }
        
        fixInsert(newNode);
        return {iterator(newNode, this), true};
    }
    
    size_t erase(const Key& key) {
        Node* z = findNode(key);
        if (!z) return 0;
        
        Node* y = z;
        Node* x;
        Node* xParent;
        Color yOriginalColor = y->color;
        
        if (!z->left) {
            x = z->right;
            xParent = z->parent;
            transplant(z, z->right);
        } else if (!z->right) {
            x = z->left;
            xParent = z->parent;
            transplant(z, z->left);
        } else {
            y = minimum(z->right);
            yOriginalColor = y->color;
            x = y->right;
            if (y->parent == z) {
                xParent = y;
            } else {
                xParent = y->parent;
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }
            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->color = z->color;
        }
        
        Node* p = xParent;
        while (p) {
            updateSize(p);
            p = p->parent;
        }
        
        delete z;
        tree_size--;
        
        if (yOriginalColor == BLACK) {
            fixDelete(x, xParent);
        }
        
        return 1;
    }
    
    iterator find(const Key& key) const {
        Node* node = findNode(key);
        return node ? iterator(node, this) : end();
    }
    
    size_t range(const Key& l, const Key& r) const {
        if (comp(r, l)) return 0;
        
        size_t count = 0;
        Node* curr = root;
        
        while (curr) {
            if (comp(curr->key, l)) {
                curr = curr->right;
            } else if (comp(r, curr->key)) {
                curr = curr->left;
            } else {
                count++;
                if (curr->left) {
                    Node* leftNode = curr->left;
                    while (leftNode) {
                        if (comp(leftNode->key, l)) {
                            leftNode = leftNode->right;
                        } else {
                            count++;
                            if (leftNode->right) count += countInRange(leftNode->right, l, r);
                            leftNode = leftNode->left;
                        }
                    }
                }
                if (curr->right) {
                    Node* rightNode = curr->right;
                    while (rightNode) {
                        if (comp(r, rightNode->key)) {
                            rightNode = rightNode->left;
                        } else {
                            count++;
                            if (rightNode->left) count += countInRange(rightNode->left, l, r);
                            rightNode = rightNode->right;
                        }
                    }
                }
                break;
            }
        }
        
        return count;
    }
    
    size_t countInRange(Node* node, const Key& l, const Key& r) const {
        if (!node) return 0;
        
        if (comp(node->key, l)) {
            return countInRange(node->right, l, r);
        } else if (comp(r, node->key)) {
            return countInRange(node->left, l, r);
        } else {
            return 1 + countInRange(node->left, l, r) + countInRange(node->right, l, r);
        }
    }
    
    size_t size() const noexcept { return tree_size; }
    
    iterator lower_bound(const Key& key) const {
        Node* curr = root;
        Node* result = nullptr;
        
        while (curr) {
            if (!comp(curr->key, key)) {
                result = curr;
                curr = curr->left;
            } else {
                curr = curr->right;
            }
        }
        
        return result ? iterator(result, this) : end();
    }
    
    iterator upper_bound(const Key& key) const {
        Node* curr = root;
        Node* result = nullptr;
        
        while (curr) {
            if (comp(key, curr->key)) {
                result = curr;
                curr = curr->left;
            } else {
                curr = curr->right;
            }
        }
        
        return result ? iterator(result, this) : end();
    }
    
    iterator begin() const noexcept {
        if (!root) return end();
        return iterator(minimum(root), this);
    }
    
    iterator end() const noexcept {
        return iterator(nullptr, this);
    }
};

#endif
