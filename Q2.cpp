#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

// Function to display circular linked list with head repeated at end
void display(Node* head) {
    if (!head) return;

    Node* temp = head;

    // Print all nodes once
    do {
        cout << temp->data << " ";
        temp = temp->next;
    } while (temp != head);

    // Print head again
    cout << head->data;
}

int main() {
    // Creating circular list: 20 → 100 → 40 → 80 → 60 → back to 20
    Node* head = new Node{20, NULL};
    Node* n1 = new Node{100, NULL};
    Node* n2 = new Node{40, NULL};
    Node* n3 = new Node{80, NULL};
    Node* n4 = new Node{60, NULL};

    head->next = n1;
    n1->next = n2;
    n2->next = n3;
    n3->next = n4;
    n4->next = head;

    display(head);

    return 0;
}
