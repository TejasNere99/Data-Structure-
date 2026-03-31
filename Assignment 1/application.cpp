#include <iostream>
using namespace std;

class Tree
{
    char data;       // unique person id
    string name;     // person name
    int age;         // age
    string relation; // family relation

    Tree *left, *right;

public:
    Tree *Node()
    {
        char data;
        cout << "Enter Person ID (single character) : ";
        cin >> data;

        Tree *node = new Tree;
        node->data = data;

        cout << "Enter Person Name : ";
        cin >> node->name;

        cout << "Enter Age : ";
        cin >> node->age;

        cout << "Enter Relation in family : ";
        cin >> node->relation;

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
        if (choice == 2)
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

    Tree *update(Tree *root)
    {
        int choice = -1;
        while (choice != 0)
        {
            insert(root);
        up:
            cout << "Do you want to insert more ?\nEnter 1 to insert or 0 to stop\nEnter choice : ";
            cin >> choice;
            if (choice < 0 || choice > 1)
            {
                cout << "Please enter valid choice\n";
                goto up;
            }
        }
        return root;
    }

    void displayNode(Tree *root){
        if(root==NULL){
            return;
        }
        cout << "\nPerson Details :\n";
        cout << "ID       : " << root->data << endl;
        cout << "Name     : " << root->name << endl;
        cout << "Age      : " << root->age << endl;
        cout << "Relation : " << root->relation << endl;
    }

    // Inorder Traversal
    void inorder(Tree *root)
    {
        if (root == NULL)
        {
            return;
        }
        inorder(root->left);
        cout<<" "<<root->name;
        inorder(root->right);
    }
    // preorder traversal
    void preorder(Tree *root)
    {
        if (root == NULL)
        {
            return;
        }
        cout<<" "<<root->name;
        preorder(root->left);
        preorder(root->right);
    }
    // postorder traversal
    void postorder(Tree *root)
    {
        if (root == NULL)
        {
            return;
        }
        postorder(root->left);
        postorder(root->right);
        cout<<" "<<root->name;
    }
    // display techniques
    void display(Tree *root)
    {
        int choice = -1;
    up:
        cout << "\nSelect technique to traverse :\n1. Inorder Traversal\n2. Preorder Traversal\n3. Postorder Traversal\nEnter your choice : ";
        cin >> choice;
        if (choice < 1 || choice > 3)
        {
            cout << "Please enter valid choice\n";
            goto up;
        }
        switch (choice)
        {
        case 1:
            cout << "\nInorder Traversal : ";
            inorder(root);
            break;
        case 2:
            cout << "\nPreorder Traversal : ";
            preorder(root);
            break;
        case 3:
            cout << "\nPostorder Traversal : ";
            postorder(root);
            break;
        }
        cout << endl;
    }
    // int height = 0;
    void getHeight(Tree *node, int h, int *height)
    {
        if (node == NULL)
        {
            return;
        }
        getHeight(node->left, h + 1, height);
        *height = (h > *height) ? h : *height;
        getHeight(node->right, h + 1, height);
    }

    // search in tree
    bool search(Tree *node, char key)
    {
        if (node == NULL)
        {
            return false;
        }
        if (node->data == key)
        {
            displayNode(node);
            return true;
        }
        return search(node->left, key) || search(node->right, key);
        ;
    }

    // level of node
    void levelOfNode(Tree *node, char key, int l, int *level)
    {
        if (node == NULL)
        {
            return;
        }
        levelOfNode(node->left, key, l + 1, level);
        if (node->data == key)
        {
            *level = l;
        }
        levelOfNode(node->right, key, l + 1, level);
    }

    // Height of node
    void heightOfNode(Tree *node, char key, int h, int *node_height)
    {
        if (node == NULL)
        {
            return;
        }
        heightOfNode(node->left, key, h - 1, node_height);
        if (node->data == key)
        {
            *node_height = h;
        }
        heightOfNode(node->right, key, h - 1, node_height);
    }

    // leaf Nodes
    void leafNode(Tree *root)
    {
        if (root == NULL)
        {
            return;
        }
        if (root->left == NULL && root->right == NULL)
        {
            cout << " " << root->name;
        }
        leafNode(root->left);
        leafNode(root->right);
    }

    // Ancestor Node
    bool ancestor(Tree *root, char data)
    {
        if (root == NULL)
        {
            return false;
        }
        if (root->data == data)
        {
            return true;
        }
        bool left = ancestor(root->left, data);
        bool right = ancestor(root->right, data);
        if (left || right)
        {
            cout << " " << root->name;
        }
    }

    // Siblings
    void sibling(Tree *root)
    {
        int choice = -1;
    up:
        cout << "1. Display all siblings\n2. Display siblings of particular node\nEnter your choice : ";
        cin >> choice;
        if (choice < 1 && choice > 2)
        {
            cout << "Please enter valid choice\n\n";
            goto up;
        }
        if (choice == 1)
        {
            cout << "Siblings : \n";
            allSiblings(root);
        }
        else if (choice == 2)
        {
            char key;
            cout << "\nEnter a id of node : ";
            cin >> key;
            if (key == root->data)
            {
                cout << "No sibling exists for root node\n\n";
                return;
            }
            bool found = search(root, key);
            if (found)
            {
                siblingNode(root, key);
            }
            else
            {
                cout << "Node does not found in tree\n\n";
            }
        }
    }
    void allSiblings(Tree *root)
    {
        if (root == NULL)
        {
            return;
        }
        if (root->left != NULL && root->right != NULL)
        {
            cout << " " << root->left->name << "," << root->right->name << endl;
        }
        allSiblings(root->left);
        allSiblings(root->right);
    }
    bool siblingNode(Tree *root, char key)
    {
        if (root == NULL)
        {
            return false;
        }
        if (root->left != NULL && root->left->data == key)
        {
            if (root->right == NULL)
            {
                cout << "No any sibling exist\n";
            }
            else
            {
                cout << "Sibling " << " : " << root->right->name;
            }
            return true;
        }
        else if (root->right != NULL && root->right->data == key)
        {
            if (root->left == NULL)
            {
                cout << "No any sibling exist\n";
            }
            else
            {
                cout << "Sibling "<< " : " << root->left->name;
            }
            return true;
        }
        bool done = siblingNode(root->left, key);
        if (!done)
        {
            return siblingNode(root->right, key);
        }
        return true;
    }

    void currentGeneration(Tree *root,int height,int level){
        if(root==NULL){
            return;
        }
        if(height==level){
            cout<<" "<<root->name;
        }
        currentGeneration(root->left,height,level+1);
        currentGeneration(root->right,height,level+1);
    }
};

int main()
{
    Tree t;
    Tree *root = NULL;
    bool found;
    char key;
    int *height = new int;
    *height = 0;
    int *node_height = new int;
    *node_height = 0;
    int *level = new int;
    *level = 0;
    int choice = -1;
    while (choice != 0)
    {
    up:
        cout << "You can perform following operations :\n0. Stop\n1. Create new tree\n2. Update tree\n3. Calculate height of the tree\n4. Calculate depth,level and height of particular node\n5. Search node in a tree\n6. Display all leaf node\n7. Ancestor of a node\n8. Sibling of a node\n9. Display Tree\n10. Display current generation record\nEnter your choice : ";
        cin >> choice;
        if (choice < 0 || choice > 10)
        {
            cout << "Please enter valid choice\n";
            goto up;
        }
        if (choice > 1 && root == NULL)
        {
            cout << "\nNo any tree exists\n\n";
            continue;
        }
        switch (choice)
        {
        case 1:
            root = NULL;
            root = t.create();
            cout << "\nTree created successfuly\n";
            // t.display(root);
            break;
        case 2:
            // update
            root = t.update(root);
            cout << "\nTree updated successfuly\n";
            cout << "\n\n";
            // t.display(root);
            break;
        case 3:
            // get height
            *height = 0;
            t.getHeight(root, 0, height);
            cout << "\nHeight of the tree : " << *height << "\n\n";
            break;
        case 4:
            cout << "\nEnter a id to search : ";
            cin >> key;
            found = t.search(root, key);
            if (found)
            {
                // height
                *level = 0;
                *height = 0;
                t.levelOfNode(root, key, 0, level);
                cout << "Level : " << *level << endl;
                cout << "Depth : " << *level << endl;
                t.getHeight(root, 0, height);
                t.heightOfNode(root, key, *height, node_height);
                cout << "Height : " << *node_height << endl
                     << endl;
            }
            else
            {
                cout << "Node does not found in tree\n\n";
            }
            break;
        case 5:
            // Search
            cout << "\nEnter a id to search : ";
            cin >> key;
            found = t.search(root, key);
            if (found)
            {
                cout << "Node found in tree\n\n";
            }
            else
            {
                cout << "Node does not found in tree\n\n";
            }
            break;
        case 6:
            // leaf Node
            *height = 0;
            t.getHeight(root, 0, height);
            cout << "\nLeaf Nodes : ";
            t.leafNode(root);
            cout << "\n\n";
            break;
        case 7:
            // Ancestor
            cout << "\nEnter a id to search : ";
            cin >> key;
            found = t.search(root, key);
            if (found)
            {
                cout << "Ancestors : ";
                t.ancestor(root, key);
            }
            else
            {
                cout << "Node does not found in tree\n\n";
            }
            cout << "\n\n";
            break;
        case 8:
            // Sibling
            cout << "Siblings : \n";
            t.sibling(root);
            cout << "\n\n";
            break;
        case 9:
            t.display(root);
            cout << "\n\n";
            break;
        case 10:
            *height = 0;
            t.getHeight(root, 0, height);
            cout<<"Current Generation Record : ";
            t.currentGeneration(root,*height,0);
            cout << "\n\n";
            break;
        }
    }

    return 0;
}