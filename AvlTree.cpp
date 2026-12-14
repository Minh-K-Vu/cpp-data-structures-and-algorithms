#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

struct TreeNode {
    int value;
    TreeNode* left = nullptr;
    TreeNode* right = nullptr;
    int height = 1;
};

int getHeight(TreeNode* node) {
    if (node == nullptr){
        return 0;
    }
    return node->height;
};
void updateHeight(TreeNode* node) {
    node->height = 1+ std::max(getHeight(node->left), getHeight(node->right));
} ;

int balanceFactor(TreeNode* node) {
    int balance = getHeight(node->left) - getHeight(node->right);
    return balance;
}

TreeNode* rotateLeft(TreeNode* oldRoot){
    TreeNode* newRoot = oldRoot->right;
    oldRoot->right = newRoot->left;
    newRoot->left = oldRoot;

    updateHeight(oldRoot);
    updateHeight(newRoot);
    return newRoot;
}

TreeNode* rotateRight(TreeNode* oldRoot) {
    TreeNode* newRoot = oldRoot->left;
    oldRoot->left = newRoot->right;
    newRoot->right = oldRoot;
    updateHeight(oldRoot);
    updateHeight(newRoot);
    return newRoot;
}

TreeNode* insert(TreeNode* root, int value) {
    if (root == nullptr) {
        return new TreeNode{value};
    }

    if (value < root->value) {
        root->left = insert(root->left, value);
    } else {
        root->right = insert(root->right, value);
    }

    updateHeight(root);
    if (balanceFactor(root) > 1 && balanceFactor(root->left) >= 0) {
        root = rotateRight(root);
    } else if (balanceFactor(root) < -1 && balanceFactor(root->right) <= 0){
        root = rotateLeft(root);
    } else if (balanceFactor(root) > 1 && balanceFactor(root->left) < 0) {
        root->left = rotateLeft(root->left);
        root = rotateRight(root);
    } else if (balanceFactor(root) < -1 && balanceFactor(root->right) > 0) {
        root->right = rotateRight(root->right);
        root = rotateLeft(root);
    }
    return root;
}

int findMin(TreeNode* root){
    while (root->left != nullptr){
        root = root->left;
    }
    return root->value;
}

TreeNode* rebalance(TreeNode* root){
    updateHeight(root);
    if (balanceFactor(root) > 1 && balanceFactor(root->left) >= 0) {
        root = rotateRight(root);
    } else if (balanceFactor(root) < -1 && balanceFactor(root->right) <= 0){
        root = rotateLeft(root);
    } else if (balanceFactor(root) > 1 && balanceFactor(root->left) < 0) {
        root->left = rotateLeft(root->left);
        root = rotateRight(root);
    } else if (balanceFactor(root) < -1 && balanceFactor(root->right) > 0) {
        root->right = rotateRight(root->right);
        root = rotateLeft(root);
    }
    return root;
}

TreeNode* erase(TreeNode* root, int target){
    if (root == nullptr){
        return root;
    } else if (root->value < target){
        root->left = erase(root->left, target);
    } else if (root->value > target){
        root->right = erase(root->right, target);
    } else if (target == root->value){
        if (root->left == nullptr){
            TreeNode* replacement = root->right;
            delete root;
            return replacement;
        }
        if (root->right == nullptr){
            TreeNode* replacement = root->left;
            delete root;
            return replacement;
        }
        int replacementValue = findMin(root);
        root->value = replacementValue;
        root->right = erase(root->right, replacementValue);
    }
    return rebalance(root);
}


int main() {
    TreeNode* root = nullptr;
    root = insert(root, 10);
    root = insert(root, 20);
    root = insert(root, 30);
    std::cout << "Root = " << root->value << '\n';
    std::cout << "Height = " << getHeight(root) << '\n';
    std::cout << "Balance factor = " << balanceFactor(root) << '\n';
}