#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <algorithm> // For std::find_if

// The minimum degree of the B-Tree.
// Max keys = 2*t - 1 (e.g., 5 keys for t=3)
// Min keys = t - 1   (e.g., 2 keys for t=3)
const int t = 3;

// A node in the B-Tree
struct BTreeNode {
    std::vector<int> keys;
    std::vector<std::string> values;
    std::vector<BTreeNode*> children;
    int n;          // Current number of keys
    bool isLeaf;    // Is this node a leaf?

    // Constructor
    BTreeNode(bool leaf);
    // Destructor (to be handled by BTree::destroyTree, but good practice)
    ~BTreeNode() = default; 

    // Utility functions for search and insert
    int findKey(int k);
    std::string* search(int k);
    void insertNonFull(int k, const std::string& v);
    void splitChild(int i, BTreeNode* y);
    void traverse();

    // --- NEW DELETION HELPERS ---
    // Function to remove key k from the subtree rooted with this node
    void removeKey(int k);

    // Remove key at idx from a leaf node
    void removeFromLeaf(int idx);
    
    // Remove key at idx from a non-leaf node
    void removeFromNonLeaf(int idx);

    // Get the predecessor/successor for replacement during non-leaf deletion
    int getPred(int idx);
    int getSucc(int idx);

    // Fill up child C[idx] which has less than t-1 keys
    void fill(int idx);
    
    // Borrow a key from C[idx-1]
    void borrowFromPrev(int idx);

    // Borrow a key from C[idx+1]
    void borrowFromNext(int idx);
    
    // Merge child C[idx] with C[idx+1]
    void merge(int idx);
    
    friend class BTree;
};

// The B-Tree class
class BTree {
private:
    BTreeNode* root; // Pointer to the root node

public:
    // Constructor and Destructor
    BTree();
    ~BTree();

    // Public API
    std::string* search(int k);
    void insert(int k, const std::string& v);
    void remove(int k); // Public remove function
    void traverse();

private:
    // Helper function to recursively delete the tree
    void destroyTree(BTreeNode* node);
};