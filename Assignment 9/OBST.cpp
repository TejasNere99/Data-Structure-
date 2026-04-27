#include <iostream>

using namespace std;

class Table
{
public:
    int w, c, r;
    Table()
    {
        w = 0;
        c = 0;
        r = 0;
    }
    Table(int w, int c, int r)
    {
        this->w = w;
        this->c = c;
        this->r = r;
    }
};

class Node
{
public:
    string data;
    Node *left, *right;

    Node(string data)
    {
        this->data = data;
        left = right = NULL;
    }
};

class Store
{

public:
    int n;
    string *items;
    int *p, *q;
    Table **t;
    void accept()
    {
        cout << "Enter the number of items : ";
        cin >> n;
        items = new string[n + 1];
        p = new int[n + 1];
        q = new int[n + 1];
        t = new Table *[n + 1];
        cout << "Enter the name of the items and its successful probability : \n";
        for (int i = 1; i <= n; i++)
        {
            cout << "Item " << i << ": ";
            cin >> items[i];
            cout << "p[" << i << "] : ";
            cin >> p[i];
        }
        cout << "\nEnter " << n + 1 << " unsuccessful probabities : \n";
        for (int i = 0; i <= n; i++)
        {
            cout << "q[" << i + 1 << "] : ";
            cin >> q[i];
            t[i] = new Table[n + 1 - i];
        }
    }

    void create()
    {
        for (int i = 0; i < n + 1; i++)
        {
            t[i][i].w = q[i];
            t[i][i].c = 0;
            t[i][i].r = 0;
        }
        for (int diff = 1; diff <= n; diff++)
        {
            for (int i = 0; i <= n - diff; i++)
            {
                int j = i + diff;
                t[i][j].w = p[j] + q[j] + t[i][j - 1].w;
                int Cmin = 999, K = 0;
                for (int k = i + 1; k <= j; k++)
                {
                    int c = t[i][k - 1].c + t[k][j].c;
                    if (Cmin > c)
                    {
                        Cmin = c;
                        K = k;
                    }
                }
                t[i][j].c = Cmin + t[i][j].w;
                t[i][j].r = K;
            }
        }
        cout << "Table Created : \n\n";
        displayTable();
    }

    Node *tree(int i, int j)
    {
        if (i == j)
        {
            return NULL;
        }
        int k = t[i][j].r;
        Node *newNode = new Node(items[k]);
        newNode->left = tree(i, k - 1);
        newNode->right = tree(k, j);
        return newNode;
    }
    void display(Node *root)
    {
        if (root == NULL)
        {
            return;
        }
        cout << " " << root->data;
        display(root->left);
        display(root->right);
    }
    void displayTable()
    {
        for (int diff = 0; diff <= n; diff++)
        {
            for (int i = 0; i <= n - diff; i++)
            {
                int j = i + diff;
                cout << "w : " << t[i][j].w << ",c : " << t[i][j].c << ",r : " << t[i][j].r << " | ";
            }
            cout << endl;
        }
        cout << "\n\n";
    }
};

int main()
{
    Store s;
    Node *root = NULL;
    int choice = -1;
    while (choice != 3)
    {
    up:
        cout << "Welcome to store items manager following operations you can perform\n1. Enter items and probabilites(create OBST)\n2. Display OBST\n3. Exit\nEnter your choice : ";
        cin >> choice;
        if (choice < 1 || choice > 3)
        {
            cout << "Please enter valid choice\n";
            goto up;
        }
        switch (choice)
        {
        case 1:
            s.accept();
            s.create();
            root = s.tree(0, s.n);
            break;
        case 2:
            if(root == NULL){
                cout<<"Tree is not created\n";
                break;
            }
            s.display(root);
            break;
        }
    }

    return 0;
}