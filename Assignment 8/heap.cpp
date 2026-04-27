#include <iostream>

using namespace std;

class Heap
{
public:
    int arr[100];
    int idx = -1;

    void insert(int heapType)
    {
        int data;
        cout << "\nEnter the number that you want to insert : ";
        cin >> data;
        idx++;
        arr[idx] = data;

        int childIdx = idx;

        while (childIdx > 0)
        {
            int parrIdx = childIdx / 2;
            if ((arr[parrIdx] > arr[childIdx] && heapType == 1) || (arr[parrIdx] < arr[childIdx] && heapType == 2))
            {
                break;
            }
            int temp = arr[parrIdx];
            arr[parrIdx] = arr[childIdx];
            arr[childIdx] = temp;
            childIdx = parrIdx;
        }
    }

    void create(int *heapType)
    {
        idx = -1;
        // int ch = -1;
    up:
        cout << "\nSelect type of heap : \n1. Max Heap\n2. Min Heap\nEnter your choice : ";
        cin >> *heapType;

        if (*heapType < 1 || *heapType > 2)
        {
            cout << "\nPlease Enter valid choice \n";
            goto up;
        }
        // *heapType = ch;

        int n;
        cout << "Enter how many numbers do you want to insert : ";
        cin >> n;
        for (int i = 0; i < n; i++)
        {
            insert(*heapType);
        }
    }
    void heapSortUtil(int heapType, int len)
    {
        int i = 0;
        while ((2 * i + 1) <= len)
        {
            int leftIdx = 2 * i + 1;
            int rightIdx = 2 * i + 2;
            int childIdx;
            if (rightIdx > len)
            {
                childIdx = leftIdx;
            }
            else
            {
                if (heapType == 1)
                {
                    childIdx = arr[leftIdx] > arr[rightIdx] ? leftIdx : rightIdx;
                }
                else
                {
                    childIdx = arr[leftIdx] < arr[rightIdx] ? leftIdx : rightIdx;
                }
            }
            if ((arr[childIdx] < arr[i] && heapType == 1) || (arr[childIdx] > arr[i] && heapType == 2))
            {
                break;
            }
            int temp = arr[childIdx];
            arr[childIdx] = arr[i];
            arr[i] = temp;
            i = childIdx;
        }
    }
    void heapSort(int heapType)
    {
        if(idx==-1){
            cout<<"\nHeap is Empty\n";
            return;
        }
        int i = idx;
        int temp[100];
        for (int i = 0; i <= idx; i++)
        {
            temp[i] = arr[i];
        }
        while (i >= 0)
        {
            int temp = arr[0];
            arr[0] = arr[i];
            arr[i] = temp;
            cout << arr[i] << " ";
            heapSortUtil(heapType, i - 1);
            i--;
        }
        for (int i = 0; i <= idx; i++)
        {
            arr[i] = temp[i];
        }
    }
};

int main()
{
    Heap h;
    int *heapType = new int(-1);
    int choice = -1;
    while (choice != 5)
    {
    up:
        cout << "\nHeap operations you can perform : \n1. Create heap\n2. Insert heap\n3. Heap Sort\n4. Delete\n5. Exit\nEnter your choice : ";
        cin >> choice;
        if (choice < 1 || choice > 5)
        {
            cout << "\nPlease enter valid choice\n";
            goto up;
        }
        if(choice>=2 && choice<=4 && *heapType==-1){
            cout<<"\nHeap is not created yet\n";
            goto up;
        }
        switch (choice)
        {
        case 1:
            h.create(heapType);
            break;
        case 2:
            h.insert(*heapType);
            break;
        case 3:
            h.heapSort(*heapType);
            break;
        case 4:
            if(h.idx==-1){
                cout<<"\nHeap is empty\n";
                continue;
            }
            cout<<"Deleted element : "<<h.arr[0]<<endl;
            int temp = h.arr[0];
            h.arr[0] = h.arr[h.idx];
            h.arr[h.idx] = temp;
            h.idx--;
            h.heapSortUtil(*heapType,h.idx);
            break;
        }
    }

    // h.create(heapType);
    // h.heapSort(*heapType);
    return 0;
}