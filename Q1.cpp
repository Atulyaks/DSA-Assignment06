#include <iostream>
using namespace std;

/************* CIRCULAR LINKED LIST **************/
struct CNode {
    int data;
    CNode* next;
};
CNode* last = NULL;

void insertC(int x) {
    CNode* t = new CNode{x, NULL};
    if (!last) t->next = t, last = t;
    else t->next = last->next, last->next = t, last = t;
}
void deleteC(int x) {
    if (!last) return;
    CNode *p = last->next, *q = last;
    do {
        if (p->data == x) {
            if (p == q) { delete p; last = NULL; return; }
            q->next = p->next;
            if (p == last) last = q;
            delete p; return;
        }
        q = p; p = p->next;
    } while (p != last->next);
}
bool searchC(int x) {
    if (!last) return false;
    CNode* p = last->next;
    do { if (p->data == x) return true; p = p->next; }
    while (p != last->next);
    return false;
}
void displayC() {
    if (!last) { cout<<"Empty\n"; return; }
    CNode* p = last->next;
    do { cout<<p->data<<" "; p=p->next; }
    while(p!=last->next);
    cout<<endl;
}

/************* DOUBLY LINKED LIST **************/
struct DNode {
    int data;
    DNode *next, *prev;
};
DNode* head = NULL;

void insertD(int x) {
    DNode* t = new DNode{x, head, NULL};
    if (head) head->prev = t;
    head = t;
}
void deleteD(int x) {
    DNode* p = head;
    while (p && p->data != x) p = p->next;
    if (!p) return;
    if (p->prev) p->prev->next = p->next;
    else head = p->next;
    if (p->next) p->next->prev = p->prev;
    delete p;
}
bool searchD(int x) {
    DNode* p = head;
    while (p) { if (p->data == x) return true; p = p->next; }
    return false;
}
void displayD() {
    DNode* p = head;
    while (p) cout<<p->data<<" ", p = p->next;
    cout<<endl;
}

/**************** MAIN MENU ****************/
int main() {
    int listType, op, x;

    while (1) {
        cout<<"\n1. Circular\n2. Doubly\n3. Exit\n";
        cin>>listType;
        if (listType==3) break;

        while (1) {
            cout<<"1.Insert  2.Delete  3.Search  4.Display  5.Back\n";
            cin>>op;
            if (op==5) break;

            cout<<"Enter value: ";
            cin>>x;

            if (listType==1) {
                if (op==1) insertC(x);
                else if (op==2) deleteC(x);
                else if (op==3) cout<<(searchC(x)?"Found\n":"Not Found\n");
                else displayC();
            } else {
                if (op==1) insertD(x);
                else if (op==2) deleteD(x);
                else if (op==3) cout<<(searchD(x)?"Found\n":"Not Found\n");
                else displayD();
            }
        }
    }
}
