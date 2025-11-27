#include <iostream>
using namespace std;

struct Node {
    char data;
    Node* next;
    Node* prev;
};

// Function to check palindrome
bool isPalindrome(Node* head) {
    if (!head) return true;

    Node* left = head;
    Node* right = head;

    // Move right to last node
    while (right->next != NULL)
        right = right->next;

    // Compare from both ends
    while (left != right && right->next != left) {
        if (left->data != right->data)
            return false;
        left = left->next;
        right = right->prev;
    }

    return true;
}

int main() {
    // Example: D -> A -> D
    Node* n1 = new Node{'D', NULL, NULL};
    Node* n2 = new Node{'A', NULL, n1};
    Node* n3 = new Node{'D', NULL, n2};

    n1->next = n2;
    n2->next = n3;

    if (isPalindrome(n1))
        cout << "Palindrome";
    else
        cout << "Not Palindrome";

    return 0;
}
