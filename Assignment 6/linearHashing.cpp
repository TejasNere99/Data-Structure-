#include <iostream>
using namespace std;

class HashTable
{
public:
    int prn,no;
    string name;
    float per;
    int chain;
    HashTable(int prn,string name,int no,float per)
    {
        this->prn = prn;
        this->name = name;
        this->no = no;
        this->per = per;
    }
}hash[10];

class key
{
public:
    int prn,no;
    string name;
    float per;
    int chain;
    HashTable(int prn,string name,int no,float per)
    {
        this->prn = prn;
        this->name = name;
        this->no = no;
        this->per = per;
    }
}hash[10];

int hashFunction(int key)
{
    return key % 10;
}

void display(LinkedList *hashTable[], int m)
{
    cout << "Hash Table : \n";
    cout << "Index\tKey\n";
    LinkedList *temp = NULL;
    for (int i = 0; i < m; i++)
    {
        cout << i;
        cout << "\t";
        temp = hashTable[i];
        while (temp != NULL)
        {
            cout << "-> " << temp->data;
            temp = temp->next;
        }
        cout << "\n";
    }
}

void search(LinkedList *hashTable[], int m)
{
    int k;
    cout << "Enter the key that you want to search : ";
    cin >> k;
    int index = hashFunction(k, m);
    LinkedList *temp = hashTable[index];
    bool flag = false;
    while (temp != NULL)
    {
        if (temp->data == k)
        {
            cout << "Key present at location " << index << endl;
            flag = true;
            break;
        }
        temp = temp->next;
    }
    if (flag == false)
    {
        cout << "Not found\n";
    }
}
void insert(){
    int n;
    cout << "Enter the number of keys do you want to insert : ";
    cin >> n;

    for(int i=0;i<n;i++){

    }
}

void create()
{
    // cout << "Enter keys : \n";
    for (int i = 0; i < n; i++)
    {
        hash[i].prn = -1;
        hash[i].chain = -2;
    }

    
}
int main()
{

    int n, m;
    int choice = -1;
    bool flag = false;
    LinkedList **hashTable;
    while (choice != 4)
    {
    up:
        cout << "Operations : \n1. Create hash table\n2. Display hash table\n3. Search Key\n4. Exit\nEnter your choice : ";
        cin >> choice;
        if (choice < 1 || choice > 4)
        {
            cout << "Invalid choice\n";
            goto up;
        }
        switch (choice)
        {
        case 1:
            
            hashTable = new LinkedList *[m];
            create(n, m, hashTable);
            flag = true;
            break;
        case 2:
            if (flag)
            {
                display(hashTable, m);
            }
            else
            {
                cout << "\nNo hash table created yet !!" << endl;
            }
            break;
        case 3:
            if (flag)
            {
                search(hashTable, m);
            }
            else
            {
                cout << "\nNo hash table created yet !!" << endl;
            }
            break;
        }
    }
    return 0;
}