#include <string>
#include <iostream>
#include <vector>

struct TrieNode {
    TrieNode* children[26]{};
    bool isWord = false;
};

void insert(TrieNode* root, std::string& word){
    TrieNode* current = root;
    for (char letter : word){
        int index = letter - 'a';
        if (current->children[index] == nullptr){
            current->children[index] = new TrieNode;
        }
        current = current->children[index];
    }
    current->isWord = true;
};

bool contains(TrieNode* root, std::string& word){
    TrieNode* current = root;
    for (char letter : word) {
        int index = letter - 'a';
        if (current->children[index] == nullptr){
            return false;
        }
        current = current->children[index];
    };
    return current->isWord;
};


bool startsWith(TrieNode* root, std::string& word){
    TrieNode* current = root;
    for (char letter : word){
        int index = letter - 'a';
        if (current->children[index] == nullptr){
            return false;
        }
        current = current->children[index];
    }
    return true;
}

void clearTrie(TrieNode* root) {
    for (auto child : root->children) {
        if (child != nullptr){
            clearTrie(child);
            delete child;
            child = nullptr;
        }
    }

    root->isWord = false;
}

bool erase(TrieNode* root, std::string& word) {
    TrieNode* current = root;
    std::vector<TrieNode*> path = {root};
    for (char letter : word) {
        int index = letter - 'a';
        if (current->children[index] == nullptr){
            return false;
        }
        current = current->children[index];
        path.push_back(current);
    }
    if (current->isWord == false){
        return false;
    }
    current->isWord = false;
    int i = path.size()-1;
    while (i > 0){
        TrieNode* node = path[i];
        bool hasChildren = false;
        for (auto child : node->children){
            if (child != nullptr){
                hasChildren = true;
                break;
            }
        }
        if (path[i]->isWord == true || hasChildren){
            break;
        }
        TrieNode* parent = path[i-1];
        int index = word[i - 1] - 'a';
        parent->children[index] = nullptr;
        delete node;
        --i;
    }
    return true;
}

int main() {
    TrieNode root;
    std::string word = "chicken";
    std::string word2 = "chick";
    insert(&root, word);
    bool containsChicken = contains(&root, word);
    bool containsChick = contains(&root, word2);
    bool startsChick = startsWith(&root, word2);
    std::cout<< containsChicken << '\n';
    std::cout<< containsChick << '\n';
    std::cout<< startsChick << '\n';
}