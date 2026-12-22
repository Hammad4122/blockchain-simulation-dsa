#ifndef MERKLE_TREE_H
#define MERKLE_TREE_H

#include <string>
#include <vector>
#include <memory>

using namespace std;

struct MerkleNode {
    string hash;
    shared_ptr<MerkleNode> left;
    shared_ptr<MerkleNode> right;
    
    MerkleNode(const string& h) : hash(h), left(nullptr), right(nullptr) {}
    MerkleNode(const string& h, shared_ptr<MerkleNode> l, shared_ptr<MerkleNode> r) 
        : hash(h), left(l), right(r) {}
};

class MerkleTree {
private:
    shared_ptr<MerkleNode> root;
    
    shared_ptr<MerkleNode> buildTree(vector<shared_ptr<MerkleNode>>& nodes);
    void displayTree(shared_ptr<MerkleNode> node, int level) const;
    
public:
    MerkleTree() : root(nullptr) {}
    MerkleTree(const vector<string>& data);
    
    string getRoot() const;
    void display() const;
    bool verify(const string& data, const vector<string>& proof) const;
};

#endif
