#include<iostream>
using namespace std;

class LinkedList{
    public:
    int data;
    LinkedList *next;
    LinkedList(int data,LinkedList *next){
        this->data = data;
        this->next = next;
    }
};

int hashFunction(int key,int m){
    return key%m;
}
void display(LinkedList *hashTable[],int m){
    cout<<"Hash Table : \n";
    cout<<"Index\tKey\n";
    LinkedList *temp = NULL;
    for(int i=0;i<m;i++){
        cout<<i;
        cout<<"\t";
        temp = hashTable[i];
        while(temp!=NULL){
            cout<<"-> "<<temp->data;
            temp = temp->next;
        }
        cout<<"\n";
    }
}
void search(LinkedList *hashTable[],int m){
    int k;
    cout<<"Enter the key that you want to search : ";
    cin>>k;
    int index = hashFunction(k,m);
    LinkedList *temp = hashTable[index];
    bool flag = false;
    while(temp!=NULL){
        if(temp->data==k){
            cout<<"Key present at location "<<index<<endl;
            flag = true;
            break;
        }
        temp = temp->next;
    }
    if(flag==false){
        cout<<"Not found\n";
    }
}
int main(){

    int n,m;
    cout<<"Enter the number of keys do you want to insert : ";
    cin>>n;
    int keys[n];
    cout<<"Enter keys : \n";
    for(int i=0;i<n;i++){
        cin>>keys[i];
    }
    cout<<"Enter the size of the hash table : ";
    cin>>m;
    LinkedList *hashTable[m];
    for(int i=0;i<m;i++){
        hashTable[i] = new LinkedList(-1,NULL);
    }
    LinkedList *temp = NULL;
    for(int i=0;i<n;i++){
        int index = hashFunction(keys[i],m);
        if(hashTable[index]->data!=-1){
            temp = hashTable[index];
            while(temp->next!=NULL){
                temp = temp->next;
            }
            temp->next = new LinkedList(keys[i],NULL);
        }else{
            hashTable[index]->data = keys[i];
        }   
    }
    int choice = -1;
    while(choice!=3){
        up:
        cout<<"Operations : \n1. Display hash table\n2. Search Key\n3. Exit\nEnter your choice : ";
        cin>>choice;
        if(choice<1 || choice>3){
            cout<<"Invalid choice\n";
            goto up;
        }
        switch(choice){
            case 1 : 
                display(hashTable,m);
                break;
            case 2 :
                search(hashTable,m);
                break;
        }
    }
    return 0;
}