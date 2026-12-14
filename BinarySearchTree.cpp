#include <iostream>

struct TreeNode {
    int value;
    TreeNode* left = nullptr;
    TreeNode* right = nullptr;
};

TreeNode* insert(TreeNode* root, int value) {
    if (root == nullptr){
        TreeNode* node = new TreeNode{value};
        root = node;
        return root;
    }
    if (value < root->value) {
        root->left = insert(root->left, value);
    } else {
        root->right = insert(root->right, value);
    }
    return root;
}

bool contains(TreeNode* root, int value){
    if (root == nullptr) {
        return false;
    }
    if (root->value == value) {
        return true;
    } else if (value < root->value) {
        return contains(root->left, value);
    } else if (value > root->value) {
        return contains(root->right, value);
    }
    return false;
}

void printInOrder(TreeNode* root){
    if (root != nullptr){
        printInOrder(root->left);
        std::cout << root->value << '\n';
        printInOrder(root->right);
    }
}

void clearTree(TreeNode*& root){
    if (root == nullptr){
        return;
    };
    clearTree(root->left);
    clearTree(root->right);
    delete root;
    root = nullptr;
}

int findMin(TreeNode* root){
    while (root->left != nullptr){
        root = root->left;
    }
    return root->value;
}

int findMax(TreeNode* root){
    while (root->right != nullptr){
        root = root->right;
    }
    return root->value;
}

TreeNode* erase(TreeNode* root, int target){
    if (root == nullptr){
        return root;
    }
    if (target < root->value) {
        root->left = erase(root->left, target);
    } else if (target > root->value){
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
        return root;
    }
    return root;
}

int main(){
    TreeNode* root = nullptr;
    root = insert(root, 4);
    root = insert(root, 9);
    root = insert(root, 5);
    std::cout << root->value << '\n';
    std::cout << root->right->value << '\n';
    std::cout << root->right->left->value << '\n';
    std::cout << "Does the tree contain 9: " << contains(root, 8) << '\n'; 
    std::cout << "The minimum number in the tree is: " << findMin(root) << '\n';
    std::cout << "The maximum number in the tree is: " << findMax(root) << '\n';
    printInOrder(root);
    clearTree(root);
    printInOrder(root);
}