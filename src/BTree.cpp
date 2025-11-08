#include "BTree.h"
#include <iostream>
#include <algorithm>
#include <stdexcept>

// --- BTreeNode Implementation ---

BTreeNode::BTreeNode(bool leaf) : isLeaf(leaf), n(0) {
    keys.resize(2 * t - 1);
    values.resize(2 * t - 1);
    children.resize(2 * t, nullptr);
}

int BTreeNode::findKey(int k) {
    int idx = 0;
    while (idx < n && keys[idx] < k) {
        ++idx;
    }
    return idx;
}

std::string* BTreeNode::search(int k) {
    int i = findKey(k);
    if (i < n && keys[i] == k) {
        return &values[i];
    }
    if (isLeaf) {
        return nullptr;
    }
    return children[i]->search(k);
}

void BTreeNode::insertNonFull(int k, const std::string& v) {
    int i = n - 1;

    if (isLeaf) {
        while (i >= 0 && keys[i] > k) {
            keys[i + 1] = keys[i];
            values[i + 1] = values[i];
            i--;
        }
        keys[i + 1] = k;
        values[i + 1] = v;
        n = n + 1;
    } else {
        while (i >= 0 && keys[i] > k) {
            i--;
        }
        i++; 

        if (children[i]->n == 2 * t - 1) {
            splitChild(i, children[i]);
            if (keys[i] < k) {
                i++;
            }
        }
        children[i]->insertNonFull(k, v);
    }
}

void BTreeNode::splitChild(int i, BTreeNode* y) {
    BTreeNode* z = new BTreeNode(y->isLeaf);
    z->n = t - 1;

    // Copy the last t-1 keys and values from y to z
    for (int j = 0; j < t - 1; j++) {
        z->keys[j] = y->keys[j + t];
        z->values[j] = y->values[j + t];
    }

    // Copy the last t children from y to z (if y is not a leaf)
    if (!y->isLeaf) {
        for (int j = 0; j < t; j++) {
            z->children[j] = y->children[j + t];
            y->children[j + t] = nullptr; // Important: Nullify moved pointers
        }
    }

    // Reduce the number of keys in y
    y->n = t - 1;

    // Shift children of this node (parent) to make space for z
    for (int j = n; j >= i + 1; j--) {
        children[j + 1] = children[j];
    }
    children[i + 1] = z;

    // Shift keys/values of this node (parent) to make space for the new key
    for (int j = n - 1; j >= i; j--) {
        keys[j + 1] = keys[j];
        values[j + 1] = values[j];
    }
    keys[i] = y->keys[t - 1];
    values[i] = y->values[t - 1];

    n = n + 1;
}

void BTreeNode::traverse() {
    int i;
    for (i = 0; i < n; i++) {
        if (!isLeaf) {
            children[i]->traverse();
        }
        std::cout << " " << keys[i];
    }

    if (!isLeaf) {
        children[i]->traverse();
    }
}

// -----------------------------------------------------
// --- DELETION LOGIC IMPLEMENTATION (The Advanced Part) ---
// -----------------------------------------------------

void BTreeNode::removeKey(int k) {
    int idx = findKey(k);

    // Case 1: The key is in this node
    if (idx < n && keys[idx] == k) {
        if (isLeaf) {
            removeFromLeaf(idx);
        } else {
            removeFromNonLeaf(idx);
        }
    }
    // Case 2: The key is NOT in this node, and this is an internal node
    else {
        if (isLeaf) {
            std::cout << "Key " << k << " not found." << std::endl;
            return;
        }

        // is the key in the subtree rooted at children[idx]?
        bool flag = ((idx == n) ? true : false);

        // If the child C[idx] has less than t keys, fill it
        if (children[idx]->n < t) {
            fill(idx);
        }

        // The key is now guaranteed to be in the subtree rooted at children[idx]
        // or children[idx+1] (if merge happened)
        if (flag && idx > n) {
            children[idx - 1]->removeKey(k);
        } else {
            children[idx]->removeKey(k);
        }
    }
}

void BTreeNode::removeFromLeaf(int idx) {
    // Shift all keys/values after idx one step back
    for (int i = idx + 1; i < n; ++i) {
        keys[i - 1] = keys[i];
        values[i - 1] = values[i];
    }
    n--; // Decrement the count of keys
}

void BTreeNode::removeFromNonLeaf(int idx) {
    int k = keys[idx];

    // Case 3a: The child C[idx] has at least t keys
    if (children[idx]->n >= t) {
        // Find the predecessor of k (the largest key in the left subtree)
        int pred = getPred(idx);
        // Replace k with pred
        keys[idx] = pred;
        // Recursively delete pred from C[idx]
        children[idx]->removeKey(pred);
    }

    // Case 3b: The child C[idx+1] has at least t keys
    else if (children[idx + 1]->n >= t) {
        // Find the successor of k (the smallest key in the right subtree)
        int succ = getSucc(idx);
        // Replace k with succ
        keys[idx] = succ;
        // Recursively delete succ from C[idx+1]
        children[idx + 1]->removeKey(succ);
    }

    // Case 3c: Both C[idx] and C[idx+1] have t-1 keys
    else {
        // Merge k and all of C[idx+1] into C[idx]
        merge(idx);
        // Recursively delete k from C[idx] (which is now merged)
        children[idx]->removeKey(k);
    }
}

int BTreeNode::getPred(int idx) {
    // Start at the rightmost child of C[idx] and keep going right until a leaf is reached
    BTreeNode* cur = children[idx];
    while (!cur->isLeaf) {
        cur = cur->children[cur->n]; // Go to the last child
    }
    return cur->keys[cur->n - 1]; // Return the last key
}

int BTreeNode::getSucc(int idx) {
    // Start at the leftmost child of C[idx+1] and keep going left until a leaf is reached
    BTreeNode* cur = children[idx + 1];
    while (!cur->isLeaf) {
        cur = cur->children[0]; // Go to the first child
    }
    return cur->keys[0]; // Return the first key
}

void BTreeNode::fill(int idx) {
    // Borrow from previous sibling if it has extra keys
    if (idx != 0 && children[idx - 1]->n >= t) {
        borrowFromPrev(idx);
    }
    // Borrow from next sibling if it has extra keys
    else if (idx != n && children[idx + 1]->n >= t) {
        borrowFromNext(idx);
    }
    // Merge C[idx] with a sibling
    else {
        if (idx != n) {
            merge(idx);
        } else {
            merge(idx - 1);
        }
    }
}

void BTreeNode::borrowFromPrev(int idx) {
    BTreeNode* child = children[idx];
    BTreeNode* sibling = children[idx - 1];

    // Shift all of child's keys/children one step right
    for (int i = child->n - 1; i >= 0; --i) {
        child->keys[i + 1] = child->keys[i];
        child->values[i + 1] = child->values[i];
    }

    if (!child->isLeaf) {
        for (int i = child->n; i >= 0; --i) {
            child->children[i + 1] = child->children[i];
        }
    }

    // Move the key from the parent (keys[idx-1]) down to child's first key
    child->keys[0] = keys[idx - 1];
    child->values[0] = values[idx - 1];

    // Move the last child of sibling to child's first child
    if (!child->isLeaf) {
        child->children[0] = sibling->children[sibling->n];
        sibling->children[sibling->n] = nullptr; // Nullify the moved pointer
    }

    // Move the key from sibling (keys[sibling->n - 1]) up to parent's keys[idx-1]
    keys[idx - 1] = sibling->keys[sibling->n - 1];
    values[idx - 1] = sibling->values[sibling->n - 1];

    child->n += 1;
    sibling->n -= 1;
}

void BTreeNode::borrowFromNext(int idx) {
    BTreeNode* child = children[idx];
    BTreeNode* sibling = children[idx + 1];

    // Move the key from the parent (keys[idx]) down to child's last key
    child->keys[child->n] = keys[idx];
    child->values[child->n] = values[idx];

    // Move the first child of sibling to child's last child
    if (!child->isLeaf) {
        child->children[child->n + 1] = sibling->children[0];
    }

    // Move the key from sibling (keys[0]) up to parent's keys[idx]
    keys[idx] = sibling->keys[0];
    values[idx] = sibling->values[0];

    // Shift all of sibling's keys/children one step left
    for (int i = 1; i < sibling->n; ++i) {
        sibling->keys[i - 1] = sibling->keys[i];
        sibling->values[i - 1] = sibling->values[i];
    }

    if (!sibling->isLeaf) {
        for (int i = 1; i <= sibling->n; ++i) {
            sibling->children[i - 1] = sibling->children[i];
        }
        sibling->children[sibling->n] = nullptr; // Nullify the last child pointer
    }

    child->n += 1;
    sibling->n -= 1;
}

void BTreeNode::merge(int idx) {
    BTreeNode* child = children[idx];
    BTreeNode* sibling = children[idx + 1];

    // Move the key from the parent (keys[idx]) down to child's last key
    child->keys[t - 1] = keys[idx];
    child->values[t - 1] = values[idx];

    // Copy the keys and values from sibling to child
    for (int i = 0; i < sibling->n; ++i) {
        child->keys[t + i] = sibling->keys[i];
        child->values[t + i] = sibling->values[i];
    }

    // Copy the children pointers from sibling to child
    if (!child->isLeaf) {
        for (int i = 0; i <= sibling->n; ++i) {
            child->children[t + i] = sibling->children[i];
        }
    }

    // Shift keys/values in the parent one step left
    for (int i = idx + 1; i < n; ++i) {
        keys[i - 1] = keys[i];
        values[i - 1] = values[i];
    }

    // Shift children pointers in the parent one step left
    for (int i = idx + 2; i <= n; ++i) {
        children[i - 1] = children[i];
    }

    child->n += sibling->n + 1;
    n--;

    // Delete the sibling node
    delete sibling;
    children[n + 1] = nullptr; // Clear the pointer in the parent
}


// -----------------------------------------------------
// --- BTree Implementation ---
// -----------------------------------------------------

BTree::BTree() : root(nullptr) {}

BTree::~BTree() {
    if (root != nullptr) {
        destroyTree(root);
    }
}

void BTree::destroyTree(BTreeNode* node) {
    if (node == nullptr) return;

    if (!node->isLeaf) {
        for (int i = 0; i <= node->n; ++i) {
            if(node->children[i] != nullptr) {
                destroyTree(node->children[i]);
            }
        }
    }
    delete node;
}

std::string* BTree::search(int k) {
    return (root == nullptr) ? nullptr : root->search(k);
}

void BTree::traverse() {
    if (root != nullptr) {
        std::cout << "[";
        root->traverse();
        std::cout << " ]" << std::endl;
    } else {
        std::cout << "[]" << std::endl;
    }
}

void BTree::insert(int k, const std::string& v) {
    if (root == nullptr) {
        root = new BTreeNode(true);
        root->keys[0] = k;
        root->values[0] = v;
        root->n = 1;
    } else {
        if (root->n == 2 * t - 1) {
            BTreeNode* s = new BTreeNode(false);
            s->children[0] = root;
            s->splitChild(0, root);

            int i = 0;
            if (s->keys[0] < k) {
                i++;
            }
            s->children[i]->insertNonFull(k, v);
            root = s;
        } else {
            root->insertNonFull(k, v);
        }
    }
}

void BTree::remove(int k) {
    if (!root) {
        std::cout << "The tree is empty." << std::endl;
        return;
    }

    root->removeKey(k);

    // If the root node is empty after deletion, make the first child the new root
    if (root->n == 0) {
        BTreeNode* temp = root;
        // If the old root was a leaf, the tree is now empty (nullptr)
        root = (root->isLeaf) ? nullptr : root->children[0]; 
        delete temp;
    }
}