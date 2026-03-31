#include <iostream>
#include <math.h>
using namespace std;

class Student
{
public:
    int id;
    string name;
    int marks;
    Student *left, *right;

    bool check(Student *node, int marks)
    {
        if (node == NULL)
        {
            return false;
        }
        if (node->marks == marks)
        {
            return true;
        }
        else if (node->marks > marks)
        {
            return check(node->left, marks);
        }
        else
        {
            return check(node->right, marks);
        }
    }
    Student *Node(Student *node)
    {
        bool flag;
        int id;
        string name;
        int marks;
        cout << "Enter student id : ";
        cin >> id;
        cin.ignore(); // clears buffer for getline
                      // if we did not use it then due to that it will skip getline
        cout << "Enter student name : ";
        getline(cin, name);
    up:
        cout << "Enter student cet percentile (0-100) : ";
        cin >> marks;
        flag = check(node, marks);
        if (marks < 0 || marks > 100 || flag)
        {
            if (flag)
            {
                cout << "\nStudent with " << marks << " percentile already exists, Duplicate values are not allowed\n";
            }
            else
            {
                cout << "\nPlease enter valid percentile\n";
            }

            goto up;
        }
        Student *newNode = new Student;
        newNode->id = id;
        newNode->name = name;
        newNode->marks = marks;
        newNode->left = newNode->right = NULL;
        return newNode;
    }
    void insert(Student *node, Student *newNode)
    {

        if ((newNode->marks) < (node->marks))
        {
            if (node->left != NULL)
            {
                insert(node->left, newNode);
            }
            else
            {
                node->left = newNode;
            }
        }
        if ((newNode->marks) > (node->marks))
        {
            if (node->right != NULL)
            {
                insert(node->right, newNode);
            }
            else
            {
                node->right = newNode;
            }
        }
    }

    Student *create()
    {
        Student *root = new Student;
        root->id = 0;
        root->name = "root";
        root->marks = 90;
        root->left = root->right = NULL;
        int choice = -1;
        Student *newNode;
        do
        {
            newNode = Node(root);
            insert(root, newNode);
        up:
            cout << "Do you want to insert more ?\nEnter 1 to insert or 0 to stop\nEnter choice : ";
            cin >> choice;
            if (choice < 0 || choice > 1)
            {
                cout << "Please enter valid choice\n";
                goto up;
            }
        } while (choice != 0);
        return root;
    }

    Student *addNode(Student *root)
    {
        int choice = -1;
        Student *newNode;
        while (choice != 0)
        {
            newNode = Node(root);
            insert(root, newNode);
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
    
    // display without recursion
    void display(Student *root)
    {
        Student *s[50];
        int top = -1;
        Student *temp = root;
        while (!(temp == NULL && top == -1))
        {
            while (temp != NULL)
            {
                top++;
                s[top] = temp;
                temp = temp->left;
            }
            temp = s[top];
            top--;
            cout << " " << temp->name;
            temp = temp->right;
        }
    }

    int getHeight(Student *root)
    {
        Student *s[50];
        int depth[50];
        int top = -1, height = 0, h = 0;
        Student *temp = root;
        while (!(temp == NULL && top == -1))
        {
            while (temp != NULL)
            {
                top++;
                s[top] = temp;
                temp = temp->left;
                depth[top] = h;
                h++;
            }

            h = depth[top];
            height = max(h, height);
            temp = s[top];
            top--;
            temp = temp->right;
            h++;
        }
        return height;
    }

    //     // search in tree
    Student *search(Student *node, int key)
    {
        if (node == NULL)
        {
            return NULL;
        }
        if (node->id == key)
        {
            return node;
        }
        Student *right = search(node->right, key);
        if (right == NULL)
        {
            return search(node->left, key);
        }
        return right;
    }

    int count(Student *node)
    {
        if (node == NULL)
        {
            return 0;
        }
        int left = count(node->left);
        int right = count(node->right);
        return 1 + left + right;
    }

    Student *topper(Student *node)
    {
        if (node->right == NULL)
        {
            return node;
        }
        return topper(node->right);
    }

    void firstThreeToppers(Student *root, Student *toppers[])
    {
        Student *s[50];
        int top = -1;
        Student *temp = root;
        int idx = -1;
        while (!(temp == NULL && top == -1))
        {
            while (temp != NULL)
            {   
                top++;
                s[top] = temp;
                temp = temp->left;
            }
            temp = s[top];
            top--;
            // cout << " " << temp->name;
            idx++;
            if(idx==3){
                idx=2;
                toppers[0] = toppers[1];
                toppers[1] = toppers[2];
            }
            toppers[idx] = temp;
            
            temp = temp->right;
        }
    }

    void lastThreeToppers(Student *root, Student *toppers[])
    {
        Student *s[50];
        int top = -1;
        Student *temp = root;
        int idx = -1;
        while (!(temp == NULL && top == -1))
        {
            while (temp != NULL)
            {   
                top++;
                s[top] = temp;
                temp = temp->left;
            }
            temp = s[top];
            top--;
            // cout << " " << temp->name;
            idx++;
            if(idx==3){
                break;
            }
            toppers[idx] = temp;
            
            temp = temp->right;
        }
    }

    void IIT(Student *root){
        Student *s[50];
        int top = -1;
        if(root->right == NULL){
            cout<<"No any student got admission in IIT"<<endl;
            return;
        }
        cout<<"Student got admission in IIT : \n";
        Student *temp = root->right;
        while (!(temp == NULL && top == -1))
        {
            while (temp != NULL)
            {
                top++;
                s[top] = temp;
                temp = temp->left;
            }
            temp = s[top];
            top--;
            cout << " " << temp->name;
            temp = temp->right;
        }
    }
    
    void nonIIT(Student *root){
        Student *s[50];
        int top = -1;
        Student *temp = root->left;
        if(root->left==NULL){
            cout<<"No any student got admission in non IIT college"<<endl;
            return;
        }
        cout<<"Student got admission in non IIT : \n";
        while (!(temp == NULL && top == -1))
        {
            while (temp != NULL)
            {
                top++;
                s[top] = temp;
                temp = temp->left;
            }
            temp = s[top];
            top--;
            cout << " " << temp->name;
            temp = temp->right;
        }
    }
};

int main()
{
    Student t;
    Student *root = NULL;
    Student *temp;
    bool found;
    int key;
    Student *toppers[3];
    Student *topper;

    int choice = -1;
    while (choice != 0)
    {
    up:
        cout << "You can perform following operations :\n0. Stop\n1. Create new binary search tree\n2. Add new student information\n3. Search a student by id\n4. Display all students record \n5. Total number of student\n6. Height of the tree\n7. Display topper student record\n8. Display First 3 toppers record\n9. Display last 3 students records\n10. Display list of students got admission in IIT college\n11. Display list of students got admission in non IIT college\nEnter your choice : ";
        cin >> choice;
        if (choice < 0 || choice > 11)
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
            // Add node in a tree
            root = t.addNode(root);
            cout << "\nTree updated successfuly\n";
            cout << "\n\n";
            // t.display(root);
            break;
        case 3:
            // Search
            cout << "\nEnter student id to search : ";
            cin >> key;
            temp = t.search(root, key);
            if (temp != NULL)
            {
                cout << "Node found in tree\n";
                cout << "ID : " << temp->id << endl;
                cout << "Name : " << temp->name << endl;
                cout << "MHT CET Percentile : " << temp->marks << endl
                     << endl;
            }
            else
            {
                cout << "Node does not found in tree\n\n";
            }
            break;

        case 4:
            t.display(root);
            cout << "\n\n";
            break;
        case 5:
            cout << "\nTotal Students : " << t.count(root) - 1 << endl
                 << endl;
            break;
        case 6:
            // get height
            cout << "\nHeight of the tree : " << t.getHeight(root) << "\n\n";
            break;
        case 7:
            // topper
            topper = t.topper(root);
            cout << "\nTopper Student :\n";
            cout << "ID : " << topper->id << endl;
            cout << "Name : " << topper->name << endl;
            cout << "MHT CET Percentile : " << topper->marks << endl
                 << endl;
            break;
        case 8:
            // first 3 topper
            t.firstThreeToppers(root, toppers);
            cout << "\nTopper Students :\n";
            for (int i = 0; (i < 3) && (toppers[i] != NULL); i++)
            {   
                if(toppers[i]->marks==90){
                    continue;
                }
                cout << toppers[i]->name << " : " << toppers[i]->marks << endl;
            }
            cout << endl;
            break;
        case 9: // last 3 student
            t.lastThreeToppers(root, toppers);
            cout << "\nStudents with lowest cet marks :\n";
            for (int i = 0; (i < 3) && (toppers[i] != NULL); i++)
            {   
                if(toppers[i]->marks==90){
                    continue;
                }
                cout << toppers[i]->name << " : " << toppers[i]->marks << endl;
            }
            cout << endl;
            break;
        case 10:
            t.IIT(root);
            cout<<"\n\n";
            break;
        case 11:
            t.nonIIT(root);
            cout<<"\n\n";
            break;
        }
    }
    return 0;
}