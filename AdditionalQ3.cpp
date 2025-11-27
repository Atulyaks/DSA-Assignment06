#include <iostream>
using namespace std;

// Doubly linked list node
struct DNode {
    int data;
    DNode* next;
    DNode* prev;
    DNode(int val) : data(val), next(nullptr), prev(nullptr) {}
};

// Function to reverse every group of k nodes in DLL
DNode* reverseKGroup(DNode* head, int k) {
    if (!head || k <= 1) return head;

    DNode* curr = head;
    DNode* newHead = nullptr;
    DNode* groupPrev = nullptr;

    while (curr) {
        DNode* groupStart = curr;
        int count = 0;

        // Count k nodes
        while (curr && count < k) {
            curr = curr->next;
            count++;
        }

        // Reverse this group
        DNode* prev = curr;  // Will connect to next group
        DNode* node = groupStart;
        while (node != curr) {
            DNode* nextNode = node->next;
            node->next = prev;
            if (prev) prev->prev = node;
            prev = node;
            node = nextNode;
        }

        // Connect previous group to this reversed group
        if (!newHead) newHead = prev;
        if (groupPrev) {
            groupPrev->next = prev;
            prev->prev = groupPrev;
        }

        groupPrev = groupStart;
    }

    return newHead;
}

// Function to print DLL
void printDLL(DNode* head) {
    DNode* temp = head;
    while (temp) {
        cout << temp->data;
        if (temp->next) cout << " <=> ";
        temp = temp->next;
    }
    cout << endl;
}

// Helper function to create DLL from array
DNode* createDLL(int arr[], int n) {
    if (n == 0) return nullptr;
    DNode* head = new DNode(arr[0]);
    DNode* temp = head;
    for (int i = 1; i < n; i++) {
        temp->next = new DNode(arr[i]);
        temp->next->prev = temp;
        temp = temp->next;
    }
    return head;
}

// ---------------- Main ----------------
int main() {
    int arr[] = {1, 2, 3, 4, 5, 6, 7};
    int n = sizeof(arr) / sizeof(arr[0]);
    int k = 3;

    DNode* head = createDLL(arr, n);

    cout << "Original DLL: ";
    printDLL(head);

    head = reverseKGroup(head, k);

    cout << "DLL after reversing every " << k << " nodes: ";
    printDLL(head);

    return 0;
}
