#include <iostream>
using namespace std;

// --- Helper function ---
int countOnes(int n) {
    int count = 0;
    while (n) {
        count += n & 1;
        n >>= 1;
    }
    return count;
}

bool hasEvenParity(int n) {
    return countOnes(n) % 2 == 0;
}

// ----------------- CLL -----------------
struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

Node* removeEvenParityCLL(Node* head) {
    if (!head) return nullptr;

    Node* curr = head;
    Node* prev = nullptr;

    // Find tail
    Node* tail = head;
    while (tail->next != head) tail = tail->next;

    bool firstLoop = true;
    while (curr != head || firstLoop) {
        firstLoop = false;
        Node* nextNode = curr->next;
        if (hasEvenParity(curr->data)) {
            if (curr == head) {
                head = head->next;
                tail->next = head;
                delete curr;
                curr = head;
                if (head == tail) break;
            } else {
                prev->next = curr->next;
                delete curr;
                curr = prev->next;
            }
        } else {
            prev = curr;
            curr = nextNode;
        }
    }

    // Check if head node itself has even parity
    if (hasEvenParity(head->data)) return nullptr;

    return head;
}

void printCLL(Node* head) {
    if (!head) return;
    Node* temp = head;
    do {
        cout << temp->data << " ";
        temp = temp->next;
    } while (temp != head);
    cout << endl;
}

// ----------------- DLL -----------------
struct DNode {
    int data;
    DNode* next;
    DNode* prev;
    DNode(int val) : data(val), next(nullptr), prev(nullptr) {}
};

DNode* removeEvenParityDLL(DNode* head) {
    DNode* curr = head;
    while (curr) {
        DNode* nextNode = curr->next;
        if (hasEvenParity(curr->data)) {
            if (curr->prev) curr->prev->next = curr->next;
            if (curr->next) curr->next->prev = curr->prev;
            if (curr == head) head = curr->next;
            delete curr;
        }
        curr = nextNode;
    }
    return head;
}

void printDLL(DNode* head) {
    DNode* temp = head;
    while (temp) {
        cout << temp->data;
        if (temp->next) cout << " <=> ";
        temp = temp->next;
    }
    cout << endl;
}

// ----------------- Main -----------------
int main() {
    // Circular Singly Linked List
    Node* cll = new Node(9);
    cll->next = new Node(11);
    cll->next->next = new Node(34);
    cll->next->next->next = new Node(6);
    cll->next->next->next->next = new Node(13);
    cll->next->next->next->next->next = new Node(21);
    cll->next->next->next->next->next->next = cll; // circular

    cout << "Original CLL: ";
    printCLL(cll);

    cll = removeEvenParityCLL(cll);
    cout << "After removing even parity nodes: ";
    printCLL(cll);

    // Doubly Linked List
    DNode* dll = new DNode(18);*
