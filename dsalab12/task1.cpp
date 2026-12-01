#include <iostream>
using namespace std;

struct Node {
    int data;
    int height;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        height = 1;
        left = right = NULL;
    }
};

int getHeight(Node* root) {
    if (root == NULL)
        return 0;

    return root->height;
}

int getBalance(Node* root) {
    if (root == NULL)
        return 0;

    return getHeight(root->left) - getHeight(root->right);
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* temp = x->right;

    x->right = y;
    y->left = temp;

    y->height = 1 + max(getHeight(y->left), getHeight(y->right));
    x->height = 1 + max(getHeight(x->left), getHeight(x->right));

    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* temp = y->left;

    y->left = x;
    x->right = temp;

    x->height = 1 + max(getHeight(x->left), getHeight(x->right));
    y->height = 1 + max(getHeight(y->left), getHeight(y->right));

    return y;
}

Node* insert(Node* root, int value) {

    if (root == NULL)
        return new Node(value);

    if (value < root->data)
        root->left = insert(root->left, value);

    else if (value > root->data)
        root->right = insert(root->right, value);

    else
        return root;

    root->height = 1 + max(getHeight(root->left), getHeight(root->right));

    int balance = getBalance(root);

    // LL Case
    if (balance > 1 && value < root->left->data)
        return rightRotate(root);

    // RR Case
    if (balance < -1 && value > root->right->data)
        return leftRotate(root);

    // LR Case
    if (balance > 1 && value > root->left->data) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL Case
    if (balance < -1 && value < root->right->data) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

Node* minimumNode(Node* root) {
    Node* current = root;

    while (current->left != NULL)
        current = current->left;

    return current;
}

Node* deleteNode(Node* root, int value) {

    if (root == NULL)
        return root;

    if (value < root->data)
        root->left = deleteNode(root->left, value);

    else if (value > root->data)
        root->right = deleteNode(root->right, value);

    else {

        if (root->left == NULL || root->right == NULL) {

            Node* temp = root->left ? root->left : root->right;

            if (temp == NULL) {
                delete root;
                return NULL;
            }

            else {
                Node* old = root;
                root = temp;
                delete old;
            }
        }

        else {
            Node* temp = minimumNode(root->right);

            root->data = temp->data;

            root->right = deleteNode(root->right, temp->data);
        }
    }

    if (root == NULL)
        return root;

    root->height = 1 + max(getHeight(root->left), getHeight(root->right));

    int balance = getBalance(root);

    // LL
    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);

    // LR
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RR
    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);

    // RL
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void displayTree(Node* root, int space = 0) {

    if (root == NULL)
        return;

    space += 5;

    displayTree(root->right, space);

    cout << endl;

    for (int i = 5; i < space; i++)
        cout << " ";

    cout << root->data << endl;

    displayTree(root->left, space);
}

// Print largest K elements
void printLargest(Node* root, int& k) {

    if (root == NULL || k <= 0)
        return;

    printLargest(root->right, k);

    if (k > 0) {
        cout << root->data << " ";
        k--;
    }

    printLargest(root->left, k);
}

// Print smallest K elements
void printSmallest(Node* root, int& k) {

    if (root == NULL || k <= 0)
        return;

    printSmallest(root->left, k);

    if (k > 0) {
        cout << root->data << " ";
        k--;
    }

    printSmallest(root->right, k);
}

void deleteLargest(Node*& root, int k) {

    while (k > 0 && root != NULL) {
        Node* current = root;

        while (current->right != NULL)
            current = current->right;

        int value = current->data;

        root = deleteNode(root, value);

        cout << "\nDeleted: " << value << endl;

        displayTree(root);

        k--;
    }
}

void deleteSmallest(Node*& root, int k) {

    while (k > 0 && root != NULL) {
        Node* current = root;

        while (current->left != NULL)
            current = current->left;

        int value = current->data;

        root = deleteNode(root, value);

        cout << "\nDeleted: " << value << endl;

        displayTree(root);

        k--;
    }
}

int main() {

    Node* root = NULL;

    int n, value, k, choice;

    cout << "How many elements? ";
    cin >> n;

    for (int i = 0; i < n; i++) {

        cout << "Enter value: ";
        cin >> value;

        root = insert(root, value);

        cout << "\nAVL Tree after insertion:\n";
        displayTree(root);
    }

    cout << "\n1. Largest K elements";
    cout << "\n2. Smallest K elements";

    cout << "\nEnter your choice: ";
    cin >> choice;

    cout << "Enter K: ";
    cin >> k;

    cout << "\nTop K elements: ";

    if (choice == 1)
        printLargest(root, k);

    else if (choice == 2)
        printSmallest(root, k);

    else {
        cout << "Invalid choice";
        return 0;
    }

    cout << "\n\nDelete which elements?";
    cout << "\n1. Largest K";
    cout << "\n2. Smallest K";

    cout << "\nEnter choice: ";
    cin >> choice;

    cout << "Enter K: ";
    cin >> k;

    if (choice == 1)
        deleteLargest(root, k);

    else if (choice == 2)
        deleteSmallest(root, k);

    cout << "\nFinal AVL Tree:\n";
    displayTree(root);

    return 0;
}