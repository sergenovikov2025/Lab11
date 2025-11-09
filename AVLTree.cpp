// Serge Novikov 11/07/2025 Lab 11

#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <unordered_set>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

struct Node {
    int value;
    Node* left = nullptr;
    Node* right = nullptr;
    int height = 1;
    Node(int v) : value(v) {}
};

// Make AVL tree
int height(Node* n) { return n ? n->height : 0; }

Node* rotateLeft(Node* y) {
    Node* x = y->right; y->right = x->left; x->left = y;
    y->height = 1 + max(height(y->left), height(y->right));
    x->height = 1 + max(height(x->left), height(x->right));
    return x;
}

Node* rotateRight(Node* x) {
    Node* y = x->left; x->left = y->right; y->right = x;
    x->height = 1 + max(height(x->left), height(x->right));
    y->height = 1 + max(height(y->left), height(y->right));
    return y;
}

Node* balance(Node* n) {
    n->height = 1 + max(height(n->left), height(n->right));
    int bFactor = height(n->right) - height(n->left);
    if (bFactor > 1) { if(height(n->right->left) > height(n->right->right)) n->right = rotateRight(n->right); return rotateLeft(n); }
    if (bFactor < -1) { if(height(n->left->right) > height(n->left->left)) n->left = rotateLeft(n->left); return rotateRight(n); }
    return n;
}

Node* insert(Node* node, int val) {
    if(!node) return new Node(val);
    if(val < node->value) node->left = insert(node->left, val);
    else if(val > node->value) node->right = insert(node->right, val);
    return balance(node);
}

Node* remove(Node* node, int val) {
    if (!node) return nullptr;

    if (val < node->value) node->left = remove(node->left, val);
    else if (val > node->value) node->right = remove(node->right, val);
    else {
        if (!node->left) { Node* r = node->right; delete node; return r; }
        if (!node->right) { Node* l = node->left; delete node; return l; }

        // Find minimum successor in the right subtree
        Node* succ = node->right;
        while (succ->left) succ = succ->left;

        node->value = succ->value;
        node->right = remove(node->right, succ->value);
    }

    return balance(node);
}

// Serialize
void serialize(Node* n, ostringstream& out) {
    if(!n) { out << "null,"; return; }
    out << n->value << ","; // Preorder
    serialize(n->left, out);
    serialize(n->right, out);
}

// Deserialize
Node* deserializeHelper(vector<string>& values, int& currentIndex) {
    if (currentIndex >= values.size() || values[currentIndex] == "null") { 
        currentIndex++; 
        return nullptr; 
    }
    Node* node = new Node(stoi(values[currentIndex++])); // stoi - string to int
    node->left = deserializeHelper(values, currentIndex);
    node->right = deserializeHelper(values, currentIndex);
    return node;
}

Node* deserialize(string& str) {
    vector<string> values; string tmp;
    for(char c: str) (c==',' ? values.push_back(tmp), tmp="" : tmp+=c);
    if(!tmp.empty()) values.push_back(tmp);
    int idx=0; return deserializeHelper(values, idx);
}

// Output tree structure
void printTree(Node* node, const string& prefix = "", bool isLeft = true, bool isRoot = true) {
    if (!node) return;

    if (isRoot) {
        cout << node->value << "\n";
    } else {
        // Use prefix for tree structure
        cout << prefix << (isLeft ? "|- " : "`- ") << node->value << "\n";
    }

    if (!node->left && !node->right) return;

    string newPrefix = prefix + (isRoot ? "" : (isLeft ? "|  " : "   "));

    if (node->left) printTree(node->left, newPrefix, true, false);
    else if (!isRoot) cout << newPrefix << "|- \n";  //  Space for left chld

    if (node->right) printTree(node->right, newPrefix, false, false);
    else if (!isRoot) cout << newPrefix << "`- \n"; // Space for right child
}


int main() {
    srand(time(0));
    Node* root = nullptr;

    // 7 random numbers
    unordered_set<int> used;
    while(used.size() < 7) {
        int r = rand() % 100 + 1;
        if(used.count(r)) continue;
        used.insert(r);
        root = insert(root, r);
    }

    string lastSerialized = "";
    int choice;
    do {
        cout << "\nAVL Tree:\n\n";
        printTree(root);

        cout << "\nMenu:\n1.Add  2.Delete  3.Serialize  4.Deserialize  5.Exit\nChoose an operation: ";
        cin >> choice;

        if(choice == 1) {
            int value;
            cout << "Enter value to add: ";
            cin >> value;
            root = insert(root, value);
        } else if(choice == 2) {
            int value;
            cout << "Enter value to delete: ";
            cin >> value;
            root = remove(root, value);
        } else if(choice == 3) {
            ostringstream sStream;
            serialize(root, sStream);
            lastSerialized = sStream.str(); // Returns a string
            cout << "Serialized: " << lastSerialized << "\n";
        } else if(choice == 4) {
            if(lastSerialized.empty()) cout << "Serialization needed.\n";
            else {
                root = deserialize(lastSerialized);
                cout << "Deserialized tree built from last serialization string:\n";
            }
        }
    } while(choice != 5);

    return 0;
}