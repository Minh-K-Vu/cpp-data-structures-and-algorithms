#include <iostream>

enum class Colour { Red, Black };

struct TreeNode {
    int value;
    Colour colour = Colour::Red;
    TreeNode* left = nullptr;
    TreeNode* right = nullptr;
    TreeNode* parent = nullptr;
};

Colour getColour(const TreeNode* node) {
    if (node == nullptr) {
        return Colour::Black;
    }
    return node->colour;
}

TreeNode* findNode(TreeNode* root, int target) {
    while (root != nullptr) {
        if (target == root->value) {
            return root;
        }

        if (target < root->value) {
            root = root->left;
        } else {
            root = root->right;
        }
    }
    return nullptr;
}

bool contains(TreeNode* root, int target) {
    return findNode(root, target) != nullptr;
}

TreeNode* findMin(TreeNode* root) {
    while (root != nullptr && root->left != nullptr) {
        root = root->left;
    }
    return root;
}

void replaceSubtree(TreeNode*& root, TreeNode* oldRoot, TreeNode* newRoot) {
    TreeNode* parent = oldRoot->parent;
    if (parent == nullptr) {
        root = newRoot;
    } else if (oldRoot == parent->left) {
        parent->left = newRoot;
    } else {
        parent->right = newRoot;
    }

    if (newRoot != nullptr) {
        newRoot->parent = parent;
    }
}

void rotateLeft(TreeNode*& root, TreeNode* oldRoot) {
    TreeNode* newRoot = oldRoot->right;

    oldRoot->right = newRoot->left;
    if (oldRoot->right != nullptr) {
        oldRoot->right->parent = oldRoot;
    }

    replaceSubtree(root, oldRoot, newRoot);
    newRoot->left = oldRoot;
    oldRoot->parent = newRoot;
}

void rotateRight(TreeNode*& root, TreeNode* oldRoot) {
    TreeNode* newRoot = oldRoot->left;

    oldRoot->left = newRoot->right;
    if (oldRoot->left != nullptr) {
        oldRoot->left->parent = oldRoot;
    }

    replaceSubtree(root, oldRoot, newRoot);
    newRoot->right = oldRoot;
    oldRoot->parent = newRoot;
}

void fixAfterInsert(TreeNode*& root, TreeNode* node) {
    while (getColour(node->parent) == Colour::Red) {
        TreeNode* parent = node->parent;
        TreeNode* grandparent = parent->parent;
        bool parentIsLeft = parent == grandparent->left;
        TreeNode* uncle = parentIsLeft ? grandparent->right : grandparent->left;

        if (getColour(uncle) == Colour::Red) {
            parent->colour = Colour::Black;
            uncle->colour = Colour::Black;
            grandparent->colour = Colour::Red;
            node = grandparent;
            continue;
        }

        if (parentIsLeft && node == parent->right) {
            rotateLeft(root, parent);
            parent = node;
        } else if (!parentIsLeft && node == parent->left) {
            rotateRight(root, parent);
            parent = node;
        }

        parent->colour = Colour::Black;
        grandparent->colour = Colour::Red;
        if (parentIsLeft) {
            rotateRight(root, grandparent);
        } else {
            rotateLeft(root, grandparent);
        }
        break;
    }

    root->colour = Colour::Black;
}

TreeNode* insert(TreeNode* root, int value) {
    TreeNode* parent = nullptr;
    TreeNode* current = root;
    while (current != nullptr) {
        parent = current;
        if (value < current->value) {
            current = current->left;
        } else if (value > current->value) {
            current = current->right;
        } else {
            return root;
        }
    }

    TreeNode* node = new TreeNode{value};
    node->parent = parent;
    if (parent == nullptr) {
        root = node;
    } else if (value < parent->value) {
        parent->left = node;
    } else {
        parent->right = node;
    }

    fixAfterInsert(root, node);
    return root;
}

void fixAfterErase(TreeNode*& root, TreeNode* node, TreeNode* parent) {
    while (node != root && getColour(node) == Colour::Black) {
        bool nodeIsLeft = node == parent->left;
        TreeNode* sibling = nodeIsLeft ? parent->right : parent->left;

        if (sibling->colour == Colour::Red) {
            sibling->colour = Colour::Black;
            parent->colour = Colour::Red;
            if (nodeIsLeft) {
                rotateLeft(root, parent);
            } else {
                rotateRight(root, parent);
            }
            sibling = nodeIsLeft ? parent->right : parent->left;
        }

        TreeNode* nearChild = nodeIsLeft ? sibling->left : sibling->right;
        TreeNode* farChild = nodeIsLeft ? sibling->right : sibling->left;

        if (getColour(nearChild) == Colour::Black &&
            getColour(farChild) == Colour::Black) {

            sibling->colour = Colour::Red;
            node = parent;
            parent = node->parent;
            continue;
        }

        if (getColour(farChild) == Colour::Black) {
            nearChild->colour = Colour::Black;
            sibling->colour = Colour::Red;
            if (nodeIsLeft) {
                rotateRight(root, sibling);
            } else {
                rotateLeft(root, sibling);
            }
            sibling = nodeIsLeft ? parent->right : parent->left;
            farChild = nodeIsLeft ? sibling->right : sibling->left;
        }
        sibling->colour = parent->colour;
        parent->colour = Colour::Black;
        farChild->colour = Colour::Black;
        if (nodeIsLeft) {
            rotateLeft(root, parent);
        } else {
            rotateRight(root, parent);
        }
        return;
    }

    if (node != nullptr) {
        node->colour = Colour::Black;
    }
}

TreeNode* erase(TreeNode* root, int target) {
    TreeNode* node = findNode(root, target);
    if (node == nullptr) {
        return root;
    }

    if (node->left != nullptr && node->right != nullptr) {
        TreeNode* successor = findMin(node->right);
        node->value = successor->value;
        node = successor;
    }

    Colour removedColour = node->colour;
    TreeNode* replacement = node->left != nullptr ? node->left : node->right;
    TreeNode* parent = node->parent;
    replaceSubtree(root, node, replacement);
    delete node;

    if (removedColour == Colour::Black) {
        fixAfterErase(root, replacement, parent);
    }
    return root;
}

void printInOrder(TreeNode* root) {
    if (root == nullptr) {
        return;
    }

    printInOrder(root->left);
    std::cout << root->value << " ("
              << (root->colour == Colour::Red ? "red" : "black") << ")\n";
    printInOrder(root->right);
}

void clearTree(TreeNode*& root) {
    if (root == nullptr) {
        return;
    }

    clearTree(root->left);
    clearTree(root->right);
    delete root;
    root = nullptr;
}

int main() {
    TreeNode* root = nullptr;
    root = insert(root, 20);
    root = insert(root, 10);
    root = insert(root, 30);
    root = insert(root, 5);
    root = insert(root, 15);
    root = insert(root, 1);

    std::cout << "After insertion\n";
    std::cout << "Root = " << root->value << '\n';
    printInOrder(root);

    root = erase(root, 30);
    std::cout << "\nAfter erasing 30\n";
    std::cout << "Root = " << root->value << '\n';
    printInOrder(root);
    std::cout << "Contains 30 = " << std::boolalpha << contains(root, 30) << '\n';

    clearTree(root);
    return 0;
}
