#include <iostream>
#include <algorithm>
using namespace std;

class Graph
{
    string *city;
    int **arr;
    int v = 0;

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
                    cout << "How much is the distance between " << city[i] << " and " << city[j] << "\n";
                    cin >> arr[i][j];
                    arr[j][i] = arr[i][j];
                }
            }
        }
    }
    void create()
    {
        cout << "Enter total number of cities : ";
        cin >> v;
        city = new string[v];
        createUsingArray();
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
    void bellmanAlgo()
    {
        bool vis[v];
        int parr[v];
        int key[v];
        int min;
        int src;
        for (int i = 0; i < v; i++)
        {
            for (int j = 0; j < v; j++)
            {
                vis[j] = false;
                key[j] = 999;
            }
        }
        key[0] = 0;
        parr[0] = -1;
        for (int k = 0; k < v - 1; k++)
        {
            for (int i = 0; i < v - 1; i++)
            {
                min = 999;
                for (int j = 0; j < v; j++)
                {
                    if (!vis[j] && min > key[j])
                    {
                        min = key[j];
                        src = j;
                    }
                }
                vis[src] = true;
                for (int j = 0; j < v; j++)
                {
                    if (!vis[j] && arr[src][j] != 0 && (key[src] + arr[src][j]) < key[j])
                    {
                        key[j] = key[src] + arr[src][j];
                        parr[j] = src;
                    }
                }
            }
        }
        cout << "\nShortest path : \n";
        string s;
        int idx;
        for (int i = 1; i < v; i++)
        {
            idx = i;
            s = city[idx];
            while (parr[idx] != -1)
            {
                s += city[parr[idx]];
                idx = parr[idx];
            }
            reverse(s.begin(), s.end());
            cout << city[0] << " -> " << city[i] << " | Optimal Path : " << s << " | Shortest Distance : " << key[i] << endl;
        }
        cout << endl;
    }
};

int main()
{
    Graph g;
    int ch = -1;
    bool created = false;
    while (ch != 4)
    {
    up:
        cout << "Operations : \n1.Create Graph\n2.Display graph\n3.Find shortest path \n4.Exit \nEnter your choice : ";
        cin >> ch;
        if (ch < 1 || ch > 4)
        {
            cout << "Invalid input\n";
            goto up;
        }
        switch (ch)
        {
        case 1:
        restart:
            g.create();
            created = true;
            break;
        case 2:
            if (created)
            {
                g.displayArray();
            }
            else
            {
                cout << "No any graph is created \n";
            }
            break;
        case 3:
            if (created)
            {
                g.bellmanAlgo();
            }
            else
            {
                cout << "No any graph is created \n";
            }
        }
    }
    return 0;
}