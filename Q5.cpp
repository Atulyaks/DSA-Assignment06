#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

// Function to check if list is circular
bool isCircular(Node* head) {
    if (head == NULL) return false;

    Node* temp = head->next;

    while (temp != NULL && temp != head)
        temp = temp->next;

    return (temp == head);
}

int main() {
    // Example 1: Circular List
    Node* a = new Node{1, NULL};
    Node* b = new Node{2, NULL};
    Node* c = new Node{3, NULL};

    a->next = b;
    b->next = c;
    c->next = a;   // Circular

    cout << (isCircular(a) ? "Circular" : "Not Circular") << endl;

    // Example 2: Non-circular List
    Node* x = new Node{10, NULL};
    Node* y = new Node{20, NULL};
    x->next = y;

    cout << (isCircular(x) ? "Circular" : "Not Circular") << endl;

    return 0;
}
