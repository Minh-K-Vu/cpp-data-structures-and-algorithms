#include <iostream>

class Node {
    public:
    int value;
    Node* next = nullptr;

    Node() {};
    Node(int value, Node* next){
        this->value = value;
        this->next = next;
    }
};


Node* pushFront(Node* head, int value){
    Node* node = new Node(value, nullptr);
    node->next = head;
    head = node;
    return node;
}

Node* eraseFirst(Node* head, int target){
    if (head == nullptr){
        return head;
    }
    if (head->value == target){
        Node* newHead = head->next;
        delete head;
        return newHead;
    } 
    Node* previous = head;
    Node* current = head->next;
    while (current != nullptr && current->value != target){
        previous = current;
        current = current->next;
    }
    if (current != nullptr){
        previous->next = current->next;
        delete current;
    }
    return head;
}

bool recursionContains(Node* head, int target) {
    if (head == nullptr){
        return false;
    }
    if (head->value == target){
        return true;
    } else {
        return recursionContains(head->next, target);
    }
}

bool iterativeContains(Node* head, int target){
    while (head != nullptr){
        if (head->value == target){
            return true;
        }
        head = head->next;
    }
    return false;
}

int main() {
    Node* head = nullptr;
    head = pushFront(head, 1);
    head = pushFront(head, 7);
    head = pushFront(head, 8);
    bool containsOne = recursionContains(head, 1);
    std::cout << head->value << '\n';
    std::cout << head->next->value << '\n';
    std::cout << head->next->next->value << '\n';
    std::cout << "List contains one: " << containsOne << '\n';
    head = eraseFirst(head, 1);
    std::cout << "List contains one: " << recursionContains(head, 1) << '\n';
    delete head->next;
    delete head;
}