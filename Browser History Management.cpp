
#include<iostream>
#include<string>
using namespace std;

class Node{
public:
    string data;
    Node* next;

    Node(string val){
        data=val;
        next=NULL;
    }
};

class LinkedList{
private:
    Node* head;
    Node* tail;

public:
    LinkedList(){
        head=tail=NULL;
    }

    bool isEmpty(){
        return(head==NULL);
    }

    void PushFront(string val){
        Node* newNode=new Node(val);

        if(isEmpty())
            head=tail=newNode;
        else{
            newNode->next=head;
            head=newNode;
        }
    }

    string PopFront(){
        if(isEmpty())
            return "";

        Node* temp=head;
        string val=temp->data;

        head=head->next;
        delete temp;

        if(head==NULL)
            tail=NULL;

        return val;
    }

    string Top(){
        if(isEmpty())
            return "";

        return head->data;
    }

    void Display(){
        if(isEmpty()){
            cout<<"Stack is Empty!\n";
            return;
        }

        Node* temp=head;

        while(temp!=NULL){
            cout<<temp->data<<endl;
            temp=temp->next;
        }
    }

    void Clear(){
        while(!isEmpty())
            PopFront();
    }

    ~LinkedList(){
        Clear();
    }
};

class BrowserHistory{
private:
    LinkedList backStack;
    LinkedList forwardStack;
    string current;

public:
    BrowserHistory(){
        current="";
    }

    void VisitWebsite(){
        string url;

        cout<<"Enter Website URL: ";
        cin>>url;

        if(current!="")
            backStack.PushFront(current);

        current=url;
        forwardStack.Clear();

        cout<<"Website Visited Successfully!\n";
    }

    void GoBack(){
        if(backStack.isEmpty()){
            cout<<"No Previous Website Available!\n";
            return;
        }

        forwardStack.PushFront(current);
        current=backStack.PopFront();

        cout<<"Moved Back Successfully!\n";
        cout<<"Current Website: "<<current<<endl;
    }

    void GoForward(){
        if(forwardStack.isEmpty()){
            cout<<"No Forward Website Available!\n";
            return;
        }

        backStack.PushFront(current);
        current=forwardStack.PopFront();

        cout<<"Moved Forward Successfully!\n";
        cout<<"Current Website: "<<current<<endl;
    }

    void CurrentWebsite(){
        if(current==""){
            cout<<"No Website Opened!\n";
            return;
        }

        cout<<"Current Website: "<<current<<endl;
    }

    void DisplayHistory(){
        if(current==""){
            cout<<"No Browsing History Available!\n";
            return;
        }

        cout<<"\n========== BROWSER HISTORY ==========\n";

        cout<<"Current Website: "<<current<<endl;

        cout<<"\nPrevious Websites:\n";
        backStack.Display();

        cout<<"\nForward Websites:\n";
        forwardStack.Display();
    }

    void ClearHistory(){
        backStack.Clear();
        forwardStack.Clear();
        current="";

        cout<<"Browser History Cleared Successfully!\n";
    }
};

int main(){
    BrowserHistory browser;
    int choice;

    do{
        cout<<"\n========== BROWSER HISTORY MANAGEMENT ==========\n";
        cout<<"1. Visit New Website\n";
        cout<<"2. Go Back\n";
        cout<<"3. Go Forward\n";
        cout<<"4. Current Website\n";
        cout<<"5. Display Browser History\n";
        cout<<"6. Clear History\n";
        cout<<"0. Exit\n";
        cout<<"==================================================="<<endl;

        cout<<"\nEnter Choice: ";
        cin>>choice;

        switch(choice){
            case 1:
                browser.VisitWebsite();
                break;

            case 2:
                browser.GoBack();
                break;

            case 3:
                browser.GoForward();
                break;

            case 4:
                browser.CurrentWebsite();
                break;

            case 5:
                browser.DisplayHistory();
                break;

            case 6:
                browser.ClearHistory();
                break;

            case 0:
                cout<<"Exiting Browser History System...\n";
                break;

            default:
                cout<<"Invalid Choice!\n";
        }

    }while(choice!=0);

    return 0;
}
