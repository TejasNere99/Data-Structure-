#include <iostream>
using namespace std;

class Tree
{
    char data;
    Tree *left, *right;

public:
    Tree *Node()
    {
        char data;
        cout << "Enter the data of node : ";
        cin >> data;
        Tree *node = new Tree;
        node->data = data;
        node->left = node->right = NULL;
        return node;
    }
    void insert(Tree *node)
    {
        // int flag = 0;
        int choice = 0;
    up:
        cout << "Enter 1 to insert at left of " << node->data << endl;
        cout << "Enter 2 to insert at right of " << node->data << endl;
        cin >> choice;
        if (choice < 1 || choice > 2)
        {
            cout << "Please enter valid choice\n";
            goto up;
        }
        if (choice == 1)
        {
            // flag = 1;
            if (node->left != NULL)
            {
                insert(node->left);
            }
            else
            {
                node->left = Node();
            }
        }
        else if (choice == 2)
        {
            // flag = 2;
            if (node->right != NULL)
            {
                insert(node->right);
            }
            else
            {
                node->right = Node();
            }
        }
    }

    Tree *create()
    {
        Tree *root = Node();
        // cout<<root;
        int choice = -1;
        while (choice != 0)
        {
        up:
            cout << "Do you want to insert more ?\nEnter 1 to insert or 0 to stop\nEnter choice : ";
            cin >> choice;
            if (choice < 0 || choice > 1)
            {
                cout << "Please enter valid choice\n";
                goto up;
            }
            if (choice == 0)
            {
                break;
            }
            insert(root);
        }
        return root;
    }

    // Inorder Traversal
    void display(Tree *root)
    {
        if (root == NULL)
        {
            return;
        }
        display(root->left);
        cout << " " << root->data;
        display(root->right);
    }
};

int main()
{
    Tree t;
    Tree *root;
    root = t.create();
    // cout<<root;
    t.display(root);

    return 0;
}