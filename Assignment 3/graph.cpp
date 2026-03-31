#include <iostream>
using namespace std;

class LinkedList
{
public:
    string city;
    int time;
    LinkedList *next; 
    LinkedList()
    {
        city = "";
        time = 0;
        next = NULL;
    }
    LinkedList(string city, int time, LinkedList *next)
    {
        this->city = city;
        this->time = time;
        this->next = NULL;
    }
};

class Graph
{
    string *city;
    int **arr;
    int v = 0;
    LinkedList **list;

public:
    void createUsingArray()
    {
        arr = new int *[v];
        for (int i = 0; i < v; i++)
        {
            arr[i] = new int[v];
        }
        for (int i = 0; i < v; i++)
        {
            for (int j = 0; j < v; j++)
            {
                arr[i][j] = 0;
            }
        }
        cout << "Enter " << v << " cities name : \n";
        for (int i = 0; i < v; i++)
        {
            cin >> city[i];
        }
        int ch = 2;
        for (int i = 0; i < v; i++)
        {
            for (int j = 0; j < v; j++)
            {
                if (i == j || arr[i][j] != 0)
                {
                    continue;
                }
            re:
                cout << "Is path exist between " << city[j] << " to " << city[i] << endl;
                cout << "1 : Yes\n2 : No\nEnter your choice : ";
                cin >> ch;
                if (ch != 1 && ch != 2)
                {
                    cout << "Invalid input\n";
                    goto re;
                }
                if (ch == 1)
                {
                    cout << "How much time required to reach " << city[j] << " from " << city[i] << "\n";
                    cin >> arr[i][j];
                    arr[j][i] = arr[i][j];
                }
            }
        }
    }

    bool isExists(LinkedList *node, string city)
    {
        LinkedList *temp = node;
        while (temp != NULL)
        {
            if (temp->city == city)
            {
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    void addEdge(LinkedList *node, string city, int time)
    {
        LinkedList *newNode = new LinkedList(city, time, NULL);
        newNode->next = node->next;
        node->next = newNode;
    }
    void createUsingArrayList()
    {
        list = new LinkedList *[v];
        cout << "Enter " << v << " cities name : \n";
        for (int i = 0; i < v; i++)
        {
            cin >> city[i];
            list[i] = new LinkedList(city[i], 0, NULL);
        }
        int time, ch;
        for (int i = 0; i < v; i++)
        {
            for (int j = 0; j < v; j++)
            {
                if (i == j || isExists(list[i], city[j]))
                {
                    continue;
                }
            re:
                cout << "Is path exist between " << city[i] << " to " << city[j] << endl;
                cout << "1 : Yes\n2 : No\nEnter your choice : ";
                cin >> ch;
                if (ch != 1 && ch != 2)
                {
                    cout << "Invalid input\n";
                    goto re;
                }
                if (ch == 1)
                {
                    cout << "How much time required to reach " << city[j] << " from " << city[i] << " : ";
                    cin >> time;
                    addEdge(list[i], city[j], time);
                    addEdge(list[j], city[i], time);
                }
            }
        }
    }
    void create(int choice)
    {
        cout << "Enter total number of cities : ";
        cin >> v;
        city = new string[v];
        if (choice == 1)
        {
            createUsingArray();
        }
        else
        {
            createUsingArrayList();
        }
    }

    void displayArray()
    {
        if (v == 0)
        {
            cout << "Graph is not created yet !\n";
            return;
        }
        cout << "Graph representation : \n";
        cout << "\t";
        for (int i = 0; i < v; i++)
        {
            cout << city[i] << "\t";
        }
        cout << "\n";
        for (int i = 0; i < v; i++)
        {
            cout << city[i] << "\t";
            for (int j = 0; j < v; j++)
            {
                cout << arr[i][j] << "\t";
            }
            cout << "\n";
        }
    }

    void displayArrayList()
    {
        if (v == 0)
        {
            cout << "Graph is not created yet !\n";
            return;
        }
        cout << "Graph representation : \n";
        LinkedList *temp = new LinkedList();
        for (int i = 0; i < v; i++)
        {
            temp = list[i]->next;
            cout << city[i];
            while (temp != NULL)
            {
                cout << "\t-> (" << temp->time << ")" << temp->city;
                temp = temp->next;
            }
            cout << "\n";
        }
    }
};

int main()
{
    Graph g;
    int ch = -1;
    int choice = 1;
    while (ch != 3)
    {
    up:
        cout << "Operations : \n1.Create Graph\n2.Display graph\n3.Exit \nEnter your choice : ";
        cin >> ch;
        if (ch < 1 || ch > 3)
        {
            cout << "Invalid input\n";
            goto up;
        }
        switch (ch)
        {
        case 1:
        restart:
            cout << "Select technique to create graph \n1.Using 2D array\n2.Using adjacency list\nEnter your choice : ";
            cin >> choice;
            if (choice < 1 || choice > 2)
            {
                cout << "Invalid input\n";
                goto restart;
            }
            g.create(choice);
            break;
        case 2:
            if (choice == 1)
            {
                g.displayArray();
            }
            else
            {
                g.displayArrayList();
            }
            break;
        }
    }
    return 0;
}