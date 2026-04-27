#include <iostream>
using namespace std;

class Node {
public:
    int data;
    string color;
    Node *left, *right, *parent;

    Node(int data) {
        this->data = data;
        color = "RED"; // new node always RED
        left = right = parent = NULL;
    }
};

class RBTree {
private:
    Node *root;

    void leftRotate(Node *x) {
        Node *y = x->right;
        x->right = y->left;

        if (y->left != NULL)
            y->left->parent = x;

        y->parent = x->parent;

        if (x->parent == NULL)
            root = y;
        else if (x == x->parent->left)
            x->parent->left = y;
        else
            x->parent->right = y;

        y->left = x;
        x->parent = y;
    }

    void rightRotate(Node *x) {
        Node *y = x->left;
        x->left = y->right;

        if (y->right != NULL)
            y->right->parent = x;

        y->parent = x->parent;

        if (x->parent == NULL)
            root = y;
        else if (x == x->parent->left)
            x->parent->left = y;
        else
            x->parent->right = y;

        y->right = x;
        x->parent = y;
    }

    void fixInsert(Node *k) {
        while (k != root && k->parent->color == "RED") {
            Node *parent = k->parent;
            Node *grandparent = parent->parent;

            // parent is left child
            if (parent == grandparent->left) {
                Node *uncle = grandparent->right;

                // Case 1: uncle is RED
                if (uncle != NULL && uncle->color == "RED") {
                    parent->color = "BLACK";
                    uncle->color = "BLACK";
                    grandparent->color = "RED";
                    k = grandparent;
                }
                else {
                    // Case 2: Left-Right
                    if (k == parent->right) {
                        leftRotate(parent);
                        k = parent;
                        parent = k->parent;
                    }

                    // Case 3: Left-Left
                    rightRotate(grandparent);
                    string temp = parent->color;
                    parent->color = grandparent->color;
                    grandparent->color = temp;
                    k = parent;
                }
            }
            else {
                Node *uncle = grandparent->left;

                // Mirror Case 1
                if (uncle != NULL && uncle->color == "RED") {
                    parent->color = "BLACK";
                    uncle->color = "BLACK";
                    grandparent->color = "RED";
                    k = grandparent;
                }
                else {
                    // Mirror Case 2
                    if (k == parent->left) {
                        rightRotate(parent);
                        k = parent;
                        parent = k->parent;
                    }

                    // Mirror Case 3
                    leftRotate(grandparent);
                    string temp = parent->color;
                    parent->color = grandparent->color;
                    grandparent->color = temp;
                    k = parent;
                }
            }
        }

        root->color = "BLACK";
    }

    Node* insertBST(Node *root, Node *node) {
        if (root == NULL)
            return node;

        if (node->data < root->data) {
            root->left = insertBST(root->left, node);
            root->left->parent = root;
        } else if (node->data > root->data) {
            root->right = insertBST(root->right, node);
            root->right->parent = root;
        }

        return root;
    }

    void inorder(Node *node) {
        if (node == NULL) return;
        inorder(node->left);
        cout << node->data << "(" << node->color << ") ";
        inorder(node->right);
    }

public:
    RBTree() {
        root = NULL;
    }

    void insert(int data) {
        Node *node = new Node(data);
        root = insertBST(root, node);
        fixInsert(node);
    }

    void display() {
        inorder(root);
    }
};

int main() {
    RBTree tree;

    tree.insert(10);
    tree.insert(20);
    tree.insert(30);
    tree.insert(15);

    cout << "Inorder: ";
    tree.display();

    return 0;
}