#include <iostream>
#include <vector>
using namespace std;

// Node with 4 pointers
struct Node {
    int data;
    Node* next;   // right
    Node* prev;   // left
    Node* up;     // above
    Node* down;   // below
    Node(int val) : data(val), next(nullptr), prev(nullptr), up(nullptr), down(nullptr) {}
};

// Function to convert 2D matrix to 4-way doubly linked list
vector<vector<Node*>> matrixTo4WayDLL(vector<vector<int>>& mat) {
    int rows = mat.size();
    int cols = mat[0].size();

    // Create 2D vector of Node*
    vector<vector<Node*>> nodes(rows, vector<Node*>(cols, nullptr));

    // Step 1: Create all nodes
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            nodes[i][j] = new Node(mat[i][j]);

    // Step 2: Set next, prev, up, down pointers
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (j < cols - 1) nodes[i][j]->next = nodes[i][j + 1];
            if (j > 0) nodes[i][j]->prev = nodes[i][j - 1];
            if (i > 0) nodes[i][j]->up = nodes[i - 1][j];
            if (i < rows - 1) nodes[i][j]->down = nodes[i + 1][j];
        }
    }

    return nodes; // 2D array of nodes
}

// Function to print list row-wise using next pointers
void printRowWise(vector<vector<Node*>>& nodes) {
    int rows = nodes.size();
    int cols = nodes[0].size();

    for (int i = 0; i < rows; i++) {
        Node* curr = nodes[i][0]; // start of row
        while (curr) {
            cout << curr->data << " ";
            curr = curr->next;
        }
        cout << endl;
    }
}

// Function to print list column-wise using down pointers
void printColumnWise(vector<vector<Node*>>& nodes) {
    int cols = nodes[0].size();
    for (int j = 0; j < cols; j++) {
        Node* curr = nodes[0][j]; // start of column
        while (curr) {
            cout << curr->data << " ";
            curr = curr->down;
        }
        cout << endl;
    }
}

// ---------------- Main ----------------
int main() {
    vector<vector<int>> mat = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    vector<vector<Node*>> nodes = matrixTo4WayDLL(mat);

    cout << "Row-wise traversal:\n";
    printRowWise(nodes);

    cout << "\nColumn-wise traversal:\n";
    printColumnWise(nodes);

    return 0;
}
