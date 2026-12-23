#include<iostream>
#include<string>
using namespace std;
const int SIZE=10;

class Node{
public:
    int id;
    string name;
    string phone;
    string email;
    Node* next;

    Node(int i,string n,string p,string e){
        id=i;
        name=n;
        phone=p;
        email=e;
        next=NULL;
    }
};

class LinkedList{
private:
    Node* head;
    Node* tail;

public:
    LinkedList(){
        head=NULL;
        tail=NULL;
    }

    bool isEmpty(){
        return head==NULL;
    }

    Node* search(int id){
        Node* temp=head;

        while(temp!=NULL){
            if(temp->id==id){
                return temp;
            }

            temp=temp->next;
        }

        return NULL;
    }

    void insert(int id,string name,string phone,string email){
        Node* existing=search(id);

        if(existing!=NULL){
            existing->name=name;
            existing->phone=phone;
            existing->email=email;

            cout<<"Contact Already Exists! Details Updated."<<endl;
            return;
        }

        Node* newNode=new Node(id,name,phone,email);

        if(head==NULL){
            head=tail=newNode;
            return;
        }

        tail->next=newNode;
        tail=newNode;
    }

    void remove(int id){
        if(head==NULL){
            cout<<"Contact Not Found!"<<endl;
            return;
        }

        if(head->id==id){
            Node* temp=head;
            head=head->next;

            if(head==NULL){
                tail=NULL;
            }

            delete temp;
            cout<<"Contact Deleted Successfully!"<<endl;
            return;
        }

        Node* temp=head;

        while(temp->next!=NULL){
            if(temp->next->id==id){
                Node* del=temp->next;
                temp->next=del->next;

                if(del==tail){
                    tail=temp;
                }

                delete del;
                cout<<"Contact Deleted Successfully!"<<endl;
                return;
            }

            temp=temp->next;
        }

        cout<<"Contact Not Found!"<<endl;
    }

    void display(){
        Node* temp=head;

        while(temp!=NULL){
            cout<<"\nContact ID: "<<temp->id<<endl;
            cout<<"Name: "<<temp->name<<endl;
            cout<<"Phone: "<<temp->phone<<endl;
            cout<<"Email: "<<temp->email<<endl;
            cout<<"--------------------------"<<endl;

            temp=temp->next;
        }
    }

    ~LinkedList(){
        while(head!=NULL){
            Node* temp=head;
            head=head->next;
            delete temp;
        }

        tail=NULL;
    }
};

class HashMap{
private:
    LinkedList table[SIZE];

    int hashFunction(int id){
        return id%SIZE;
    }

public:
    void addContact(){
        int id;
        string name,phone,email;

        cout<<"Enter Contact ID: ";
        cin>>id;

        if(id<0){
            cout<<"Invalid Contact ID!"<<endl;
            return;
        }

        cout<<"Enter Name: ";
        cin.ignore();
        getline(cin,name);

        cout<<"Enter Phone Number: ";
        getline(cin,phone);

        cout<<"Enter Email: ";
        getline(cin,email);

        int index=hashFunction(id);

        table[index].insert(id,name,phone,email);

        cout<<"Contact Added Successfully!"<<endl;
        cout<<"Hash Index: "<<index<<endl;
    }

    void searchContact(){
        int id;

        cout<<"Enter Contact ID: ";
        cin>>id;

        int index=hashFunction(id);

        Node* contact=table[index].search(id);

        if(contact==NULL){
            cout<<"Contact Not Found!"<<endl;
            return;
        }

        cout<<"\nContact Found!"<<endl;
        cout<<"ID: "<<contact->id<<endl;
        cout<<"Name: "<<contact->name<<endl;
        cout<<"Phone: "<<contact->phone<<endl;
        cout<<"Email: "<<contact->email<<endl;
    }

    void deleteContact(){
        int id;

        cout<<"Enter Contact ID to Delete: ";
        cin>>id;

        int index=hashFunction(id);

        table[index].remove(id);
    }

    void updateContact(){
        int id;

        cout<<"Enter Contact ID to Update: ";
        cin>>id;

        int index=hashFunction(id);

        Node* contact=table[index].search(id);

        if(contact==NULL){
            cout<<"Contact Not Found!"<<endl;
            return;
        }

        cout<<"Enter New Name: ";
        cin.ignore();
        getline(cin,contact->name);

        cout<<"Enter New Phone: ";
        getline(cin,contact->phone);

        cout<<"Enter New Email: ";
        getline(cin,contact->email);

        cout<<"Contact Updated Successfully!"<<endl;
    }

    void displayAllContacts(){
        bool empty=true;

        cout<<"\n========== ALL CONTACTS =========="<<endl;

        for(int i=0;i<SIZE;i++){
            if(!table[i].isEmpty()){
                empty=false;

                cout<<"\nHash Index ["<<i<<"]"<<endl;
                table[i].display();
            }
        }

        if(empty){
            cout<<"Contact List is Empty!"<<endl;
        }
    }

    void displayHashTable(){
        cout<<"\n========== HASH TABLE =========="<<endl;

        for(int i=0;i<SIZE;i++){
            cout<<"Index ["<<i<<"] : ";

            if(table[i].isEmpty()){
                cout<<"NULL";
            }
            else{
                cout<<"Occupied";
                table[i].display();
            }

            cout<<endl;
        }
    }
};
int main(){
    HashMap contacts;
    int choice;

    do{
        cout<<"\n=================================="<<endl;
        cout<<"       CONTACT MANAGEMENT"<<endl;
        cout<<"=================================="<<endl;

        cout<<"1. Add New Contact"<<endl;
        cout<<"2. Search Contact"<<endl;
        cout<<"3. Delete Contact"<<endl;
        cout<<"4. Update Contact"<<endl;
        cout<<"5. Display All Contacts"<<endl;
        cout<<"6. Display Hash Table"<<endl;
        cout<<"0. Exit"<<endl;

        cout<<"=================================="<<endl;
        cout<<"Enter Your Choice: ";
        cin>>choice;

        switch(choice){
            case 1:
                contacts.addContact();
                break;

            case 2:
                contacts.searchContact();
                break;

            case 3:
                contacts.deleteContact();
                break;

            case 4:
                contacts.updateContact();
                break;

            case 5:
                contacts.displayAllContacts();
                break;

            case 6:
                contacts.displayHashTable();
                break;

            case 0:
                cout<<"Contact Management Closed!"<<endl;
                break;

            default:
                cout<<"Invalid Choice! Try Again."<<endl;
        }

    }while(choice!=0);

    return 0;
}

