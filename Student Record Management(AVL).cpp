#include<iostream>
#include<string>
using namespace std;

class Node{
public:
    int rollNo;
    string name;
    float marks;
    int height;
    Node* left;
    Node* right;

    Node(int roll,string n,float m){
        rollNo=roll;
        name=n;
        marks=m;
        height=0;
        left=NULL;
        right=NULL;
    }
};

class AVLTree{
private:
    Node* root;

    int getHeight(Node* node){
        if(node==NULL)
            return -1;

        return node->height;
    }

    int getBalance(Node* node){
        if(node==NULL)
            return 0;

        return getHeight(node->left)-getHeight(node->right);
    }

    int max(int a,int b){
        if(a>b)
            return a;

        return b;
    }

    Node* rotateRight(Node* y){
        Node* x=y->left;
        Node* EBR=x->right;

        x->right=y;
        y->left=EBR;

        y->height=1+max(getHeight(y->left),getHeight(y->right));
        x->height=1+max(getHeight(x->left),getHeight(x->right));

        return x;
    }

    Node* rotateLeft(Node* x){
        Node* y=x->right;
        Node* EBR=y->left;

        y->left=x;
        x->right=EBR;

        x->height=1+max(getHeight(x->left),getHeight(x->right));
        y->height=1+max(getHeight(y->left),getHeight(y->right));

        return y;
    }

    Node* insert(Node* node,int roll,string name,float marks){
        if(node==NULL)
            return new Node(roll,name,marks);

        if(roll<node->rollNo)
            node->left=insert(node->left,roll,name,marks);

        else if(roll>node->rollNo)
            node->right=insert(node->right,roll,name,marks);

        else{
            cout<<"Roll Number Already Exists!\n";
            return node;
        }

        node->height=1+max(getHeight(node->left),getHeight(node->right));

        int balance=getBalance(node);

        if(balance>1 && roll<node->left->rollNo)
            return rotateRight(node);

        if(balance<-1 && roll>node->right->rollNo)
            return rotateLeft(node);

        if(balance>1 && roll>node->left->rollNo){
            node->left=rotateLeft(node->left);
            return rotateRight(node);
        }

        if(balance<-1 && roll<node->right->rollNo){
            node->right=rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    Node* search(Node* node,int roll){
        if(node==NULL || node->rollNo==roll)
            return node;

        if(roll<node->rollNo)
            return search(node->left,roll);

        return search(node->right,roll);
    }

    Node* findMin(Node* node){
        while(node->left!=NULL)
            node=node->left;

        return node;
    }

    Node* deleteNode(Node* node,int roll){
        if(node==NULL)
            return NULL;

        if(roll<node->rollNo)
            node->left=deleteNode(node->left,roll);

        else if(roll>node->rollNo)
            node->right=deleteNode(node->right,roll);

        else{
            if(node->left==NULL){
                Node* temp=node->right;
                delete node;
                return temp;
            }

            else if(node->right==NULL){
                Node* temp=node->left;
                delete node;
                return temp;
            }

            Node* temp=findMin(node->right);

            node->rollNo=temp->rollNo;
            node->name=temp->name;
            node->marks=temp->marks;

            node->right=deleteNode(node->right,temp->rollNo);
        }

        node->height=1+max(getHeight(node->left),getHeight(node->right));

        int balance=getBalance(node);

        if(balance>1 && getBalance(node->left)>=0)
            return rotateRight(node);

        if(balance>1 && getBalance(node->left)<0){
            node->left=rotateLeft(node->left);
            return rotateRight(node);
        }

        if(balance<-1 && getBalance(node->right)<=0)
            return rotateLeft(node);

        if(balance<-1 && getBalance(node->right)>0){
            node->right=rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    void inorder(Node* node){
        if(node==NULL)
            return;

        inorder(node->left);

        cout<<"\nRoll Number: "<<node->rollNo;
        cout<<"\nName: "<<node->name;
        cout<<"\nMarks: "<<node->marks<<"\n";

        inorder(node->right);
    }

    void countStudents(Node* node,int& count){
        if(node==NULL)
            return;

        count++;

        countStudents(node->left,count);
        countStudents(node->right,count);
    }

public:
    AVLTree(){
        root=NULL;
    }

    void addStudent(){
        int roll;
        string name;
        float marks;

        cout<<"Enter Roll Number: ";
        cin>>roll;

        if(search(root,roll)!=NULL){
            cout<<"Roll Number Already Exists!\n";
            return;
        }

        cout<<"Enter Student Name: ";
        cin.ignore();
        getline(cin,name);

        cout<<"Enter Marks: ";
        cin>>marks;

        root=insert(root,roll,name,marks);

        cout<<"Student Added Successfully!\n";
    }

    void searchStudent(){
        int roll;

        cout<<"Enter Roll Number: ";
        cin>>roll;

        Node* temp=search(root,roll);

        if(temp==NULL){
            cout<<"Student Not Found!\n";
            return;
        }

        cout<<"\nStudent Found!";
        cout<<"\nRoll Number: "<<temp->rollNo;
        cout<<"\nName: "<<temp->name;
        cout<<"\nMarks: "<<temp->marks<<"\n";
    }

    void removeStudent(){
        int roll;

        cout<<"Enter Roll Number to Delete: ";
        cin>>roll;

        if(search(root,roll)==NULL){
            cout<<"Student Not Found!\n";
            return;
        }

        root=deleteNode(root,roll);

        cout<<"Student Deleted Successfully!\n";
    }

    void updateMarks(){
        int roll;
        float marks;

        cout<<"Enter Roll Number: ";
        cin>>roll;

        Node* temp=search(root,roll);

        if(temp==NULL){
            cout<<"Student Not Found!\n";
            return;
        }

        cout<<"Enter New Marks: ";
        cin>>marks;

        temp->marks=marks;

        cout<<"Marks Updated Successfully!\n";
    }

    void displayAll(){
        if(root==NULL){
            cout<<"No Student Records Available!\n";
            return;
        }

        cout<<"\n========== STUDENT RECORDS ==========\n";
        inorder(root);
    }

    void showMinimum(){
        if(root==NULL){
            cout<<"Tree Is Empty!\n";
            return;
        }

        Node* temp=findMin(root);

        cout<<"Minimum Roll Number: "<<temp->rollNo;
        cout<<"\nName: "<<temp->name<<"\n";
    }

    void showMaximum(){
        if(root==NULL){
            cout<<"Tree Is Empty!\n";
            return;
        }

        Node* temp=root;

        while(temp->right!=NULL)
            temp=temp->right;

        cout<<"Maximum Roll Number: "<<temp->rollNo;
        cout<<"\nName: "<<temp->name<<"\n";
    }

    void treeHeight(){
        cout<<"Tree Height: "<<getHeight(root)<<endl;
    }

    void totalStudents(){
        int count=0;

        countStudents(root,count);

        cout<<"Total Students: "<<count<<endl;
    }
};

int main(){
    AVLTree students;
    int choice;

    do{
        cout<<"\n========== STUDENT RECORD MANAGEMENT ==========\n";
        cout<<"1. Add Student\n";
        cout<<"2. Search Student\n";
        cout<<"3. Delete Student\n";
        cout<<"4. Update Student Marks\n";
        cout<<"5. Display All Students\n";
        cout<<"6. Find Minimum Roll Number\n";
        cout<<"7. Find Maximum Roll Number\n";
        cout<<"8. Display Tree Height\n";
        cout<<"9. Count Total Students\n";
        cout<<"0. Exit\n";

        cout<<"\nEnter Choice: ";
        cin>>choice;

        switch(choice){
            case 1:
                students.addStudent();
                break;

            case 2:
                students.searchStudent();
                break;

            case 3:
                students.removeStudent();
                break;

            case 4:
                students.updateMarks();
                break;

            case 5:
                students.displayAll();
                break;

            case 6:
                students.showMinimum();
                break;

            case 7:
                students.showMaximum();
                break;

            case 8:
                students.treeHeight();
                break;

            case 9:
                students.totalStudents();
                break;

            case 0:
                cout<<"Exiting Student Management System...\n";
                break;

            default:
                cout<<"Invalid Choice!\n";
        }

    }while(choice!=0);

    return 0;
}
