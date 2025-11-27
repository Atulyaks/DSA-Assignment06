#include <iostream>
using namespace std;

/******** Doubly Linked List Node ********/
struct DNode {
    int data;
    DNode* next;
    DNode* prev;
};

/******** Circular Linked List Node ********/
struct CNode {
    int data;
    CNode* next;
};

/******** Size of Doubly Linked List ********/
int sizeDLL(DNode* head) {
    int count = 0;
    while (head != NULL) {
        count++;
        head = head->next;
    }
    return count;
}

/******** Size of Circular Linked List ********/
int sizeCLL(CNode* head) {
    if (!head) return 0;
    int count = 0;
    CNode* temp = head;
    do {
        count++;
        temp = temp->next;
    } while (temp != head);
    return count;
}

int main() {
    // Example DLL
    DNode* d1 = new DNode{10, NULL, NULL};
    DNode* d2 = new DNode{20, NULL, d1};
    d1->next = d2;

    cout << "Size of DLL = " << sizeDLL(d1) << endl;

    // Example CLL
    CNode* c1 = new CNode{5, NULL};
    CNode* c2 = new CNode{15, NULL};
    CNode* c3 = new CNode{25, NULL};
    c1->next = c2;
    c2->next = c3;
    c3->next = c1;

    cout << "Size of CLL = " << sizeCLL(c1) << endl;

    return 0;
}
