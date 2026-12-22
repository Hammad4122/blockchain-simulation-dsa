#include "merkle_tree.h"
#include "logger.h"
#include <iostream>
#include <iomanip>

// External hash function declaration
string simpleHash(const string& input);

MerkleTree::MerkleTree(const vector<string>& data) {
    if (data.empty()) {
        root = make_shared<MerkleNode>("");
        return;
    }
    
    vector<shared_ptr<MerkleNode>> nodes;
    
    // Create leaf nodes
    for (const string& hash : data) {
        nodes.push_back(make_shared<MerkleNode>(hash));
    }
    
    root = buildTree(nodes);
}

shared_ptr<MerkleNode> MerkleTree::buildTree(vector<shared_ptr<MerkleNode>>& nodes) {
    if (nodes.empty()) {
        return nullptr;
    }
    
    if (nodes.size() == 1) {
        return nodes[0];
    }
    
    vector<shared_ptr<MerkleNode>> nextLevel;
    
    for (size_t i = 0; i < nodes.size(); i += 2) {
        shared_ptr<MerkleNode> left = nodes[i];
        shared_ptr<MerkleNode> right;
        
        if (i + 1 < nodes.size()) {
            right = nodes[i + 1];
        } else {
            // If odd number of nodes, duplicate the last one
            right = nodes[i];
        }
        
        string combinedHash = simpleHash(left->hash + right->hash);
        auto parent = make_shared<MerkleNode>(combinedHash, left, right);
        nextLevel.push_back(parent);
    }
    
    return buildTree(nextLevel);
}

string MerkleTree::getRoot() const {
    return root ? root->hash : "";
}

void MerkleTree::display() const {
    Logger::printSubHeader("Merkle Tree");
    if (root) {
        displayTree(root, 0);
    } else {
        std::cout << "  Empty tree" << std::endl;
    }
}

void MerkleTree::displayTree(shared_ptr<MerkleNode> node, int level) const {
    if (!node) return;
    
    // Display current node
    for (int i = 0; i < level; i++) {
        std::cout << "  ";
    }
    std::cout << "Hash: " << node->hash.substr(0, 10) << "..." << std::endl;
    
    // Display children
    if (node->left || node->right) {
        if (node->left) {
            displayTree(node->left, level + 1);
        }
        if (node->right && node->right != node->left) {
            displayTree(node->right, level + 1);
        }
    }
}

bool MerkleTree::verify(const string& data, const vector<string>& proof) const {
    // Simple verification implementation
    // In a real implementation, this would verify a Merkle proof
    return true;
}
