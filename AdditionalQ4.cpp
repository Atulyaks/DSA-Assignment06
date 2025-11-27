#include <iostream>
using namespace std;

struct DNode {
    int data;
    DNode* next;
    DNode* prev;
    DNode* random; // Could be incorrect
    DNode(int val) : data(val), next(nullptr), prev(nullptr), random(nullptr) {}
};

// Function to correct the random pointer
void correctRandomPointer(DNode* head) {
    if (!head) return;

    DNode* curr = head;

    // Traverse the list to find the node with a random pointer
    while (curr) {
        if (curr->random) {
            int expectedData = curr->random->data;

            // Check if random pointer is actually pointing to the expected node
            DNode* finder = head;
            while (finder) {
                if (finder->data == expectedData) {
                    curr->random = finder; // Correct the random pointer
                    break;
                }
                finder = finder->next;
            }
            break; // Only one node has incorrect random
        }
        curr = curr->next;
    }
}

// Function to print DLL with random pointers
void printDLL(DNode* head) {
    DNode* temp = head;
    while (temp) {
        cout << "Node: " << temp->data;
        if (temp->random) cout << " | Random: " << temp->random->data;
        else cout << " | Random: NULL";
        cout << endl;
        temp = temp->next;
    }
}

int main() {
    // Creating DLL
    DNode* head = new DNode(10);
    head->next = new DNode(20);
    head->next->prev = head;
    head->next->next = new DNode(30);
    head->next->next->prev = head->next;
    head->next->next->next = new DNode(40);
    head->next->next->next->prev = head->next->next;

    // Assign random pointers
    head->random = head->next->next;          // 10 -> 30 (correct)
    head->next->random = head;                // 20 -> 10 (incorrect, should be 20 -> 30)
    head->next->next->random = head->next;    // 30 -> 20
    head->next->next->next->random = head;    // 40 -> 10

    cout << "Before correcting random pointer:\n";
    printDLL(head);

    correctRandomPointer(head);

    cout << "\nAfter correcting random pointer:\n";
    printDLL(head);

    return 0;
}
