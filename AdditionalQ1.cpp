#include <iostream>
using namespace std;

// Node class
class Node {
public:
    int data;
    Node* next;
    Node(int val) {
        data = val;
        next = nullptr;
    }
};

// Function to print a circular linked list
void printList(Node* head) {
    if (!head) return;
    Node* temp = head;
    do {
        cout << temp->data << " ";
        temp = temp->next;
    } while (temp != head);
    cout << endl;
}

// Function to split a circular linked list into two halves
void splitCircularList(Node* head, Node*& head1, Node*& head2) {
    if (!head) return;

    Node *slow = head, *fast = head;

    // Find the middle using slow and fast pointers
    while (fast->next != head && fast->next->next != head) {
        slow = slow->next;
        fast = fast->next->next;
    }

    // If even number of nodes, move fast to last node
    if (fast->next->next == head)
        fast = fast->next;

    // Set the head pointers of two halves
    head1 = head;
    head2 = slow->next;

    // Make first half circular
    slow->next = head1;

    // Make second half circular
    fast->next = head2;
}

int main() {
    // Creating a circular linked list: 20 -> 100 -> 40 -> 80 -> 60 -> (back to 20)
    Node* head = new Node(20);
    head->next = new Node(100);
    head->next->next = new Node(40);
    head->next->next->next = new Node(80);
    head->next->next->next->next = new Node(60);
    head->next->next->next->next->next = head; // make circular

    Node* head1 = nullptr;
    Node* head2 = nullptr;

    splitCircularList(head, head1, head2);

    cout << "First Circular List: ";
    printList(head1);

    cout << "Second Circular List: ";
    printList(head2);

    return 0;
}
