#include <iostream>
using namespace std;

class hashTable
{
public:
    int data = -1;
    int chain = -1;
    int probe = -1;

    hashTable()
    {
        data = -1;
        chain = -1;
        probe = -1;
    }
    hashTable(int data, int probe, int chain)
    {
        this->data = data;
        this->probe = probe;
        this->chain = chain;
    }
} h[10];
int keys = 0;

int hashKey(int key)
{
    return (key % 10);
}
void insert(int key)
{   
    if (keys == 10)
    {
        cout << "\nHash Table is full\n\n";
        return;
    }
    keys++;
    int probe = 1;
    int idx = hashKey(key);
    if (h[idx].data == -1)
    {
        h[idx].data = key;
        h[idx].probe = probe;
    }
    else
    {
        while (h[idx].chain != -1)
        {   probe++;
            idx = h[idx].chain;
        }
        // probe++;
        int loc = idx;//loc++; loc=(loc+1)/10;  loc=loc+j*j;
        for (int j = 1; j < 10; j++)
        {
            probe++;
            loc = (j + idx) % 10;
            if (h[loc].data == -1)
            {
                h[loc].data = key;
                h[loc].probe = probe;
                break;
            }
        }
        h[idx].chain = loc;
    }
}


void create()
{
    int n;
up:
    cout << "Enter the number of keys do you want to insert : ";
    cin >> n;
    if (n > 10)
    {
        cout << "You can't enter more than 10 keys\n";
        goto up;
    }
    int arr[n];
    cout << "Enter the keys : \n";
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }
    for (int i = 0; i < 10; i++)
    {
        h[i] = hashTable(-1, -1, -1);
    }
    for (int i = 0; i < n; i++)
    {
        insert(arr[i]);
    }
}

void display()
{
    cout << "\n\n\t********* Hash Table *********\n\n";
    cout << "\tIndex\tKey\tProbe\tChain\n";
    for (int i = 0; i < 10; i++)
    {
        cout << "\t" << i << "\t" << h[i].data << "\t" << h[i].probe << "\t" << h[i].chain << endl;
    }
    cout << "\n";
}


void search(){
    int key;
    cout<<"Enter the key that you want to search : ";
    cin>>key;
    int loc = hashKey(key);
    bool flag = false;
    do{
        if(h[loc].data == key){
            cout<<"key is present at location : "<<loc<<endl;
            flag = true;
            break;
        }
        if(h[loc].chain == -1){
            break;
        }
        loc = h[loc].chain;
    }while(h[loc].data != -1);
    if(!flag){
        cout<<"\nKey is not present in HashTable\n";
    }
}

int main()
{

    int choice = -1;
    bool flag = false;

    while (choice != 5)
    {
    up:
        cout << "Operations : \n1. Create hash table\n2. Display hash table\n3. Search Key\n4. Insert key\n5. Exit\nEnter your choice : ";
        cin >> choice;
        if (choice < 1 || choice > 5)
        {
            cout << "Invalid choice\n";
            goto up;
        }
        switch (choice)
        {
        case 1:
            create();
            flag = true;
            break;
        case 2:
            if (flag)
            {
                display();
            }
            else
            {
                cout << "\nNo hash table created yet !!" << endl;
            }
            break;
        case 3:
            if (flag)
            {
                search();
            }
            else
            {
                cout << "\nNo hash table created yet !!" << endl;
            }
            break;
        case 4 : 
            if (flag)
            {
                int key;
                cout<<"Enter the key : ";
                cin>>key;
                insert(key);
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