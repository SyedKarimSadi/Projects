#include<iostream>
#include<string>
using namespace std;
const int SIZE=10;

class Node{
public:
    int ISBN;
    string title;
    string author;
    int quantity;
    Node* next;

    Node(int i,string t,string a,int q){
        ISBN=i;
        title=t;
        author=a;
        quantity=q;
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

    Node* search(int ISBN){
        Node* temp=head;

        while(temp!=NULL){
            if(temp->ISBN==ISBN){
                return temp;
            }

            temp=temp->next;
        }

        return NULL;
    }

    void insert(int ISBN,string title,string author,int quantity){
        Node* existing=search(ISBN);

        if(existing!=NULL){
            existing->title=title;
            existing->author=author;
            existing->quantity=quantity;

            cout<<"Book already exists! Details Updated."<<endl;
            return;
        }

        Node* newNode=new Node(ISBN,title,author,quantity);

        if(head==NULL){
            head=tail=newNode;
            return;
        }

        tail->next=newNode;
        tail=newNode;
    }

    void remove(int ISBN){
        if(head==NULL){
            cout<<"Book Not Found!"<<endl;
            return;
        }

        if(head->ISBN==ISBN){
            Node* temp=head;
            head=head->next;

            if(head==NULL){
                tail=NULL;
            }

            delete temp;

            cout<<"Book Deleted Successfully!"<<endl;
            return;
        }

        Node* temp=head;

        while(temp->next!=NULL){
            if(temp->next->ISBN==ISBN){
                Node* del=temp->next;
                temp->next=del->next;

                if(del==tail){
                    tail=temp;
                }

                delete del;

                cout<<"Book Deleted Successfully!"<<endl;
                return;
            }

            temp=temp->next;
        }

        cout<<"Book Not Found!"<<endl;
    }

    void display(){
        Node* temp=head;

        while(temp!=NULL){
            cout<<"\nISBN: "<<temp->ISBN<<endl;
            cout<<"Title: "<<temp->title<<endl;
            cout<<"Author: "<<temp->author<<endl;
            cout<<"Quantity: "<<temp->quantity<<endl;
            cout<<"----------------------"<<endl;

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

    int hashFunction(int ISBN){
        return ISBN%SIZE;
    }

public:
    void addBook(){
        int ISBN,quantity;
        string title,author;

        cout<<"Enter ISBN: ";
        cin>>ISBN;

        if(ISBN<0){
            cout<<"Invalid ISBN!"<<endl;
            return;
        }

        cout<<"Enter Book Title: ";
        cin.ignore();
        getline(cin,title);

        cout<<"Enter Author Name: ";
        getline(cin,author);

        cout<<"Enter Quantity: ";
        cin>>quantity;

        if(quantity<0){
            cout<<"Invalid Quantity!"<<endl;
            return;
        }

        int index=hashFunction(ISBN);

        table[index].insert(ISBN,title,author,quantity);

        cout<<"Book Added Successfully!"<<endl;
        cout<<"Hash Index: "<<index<<endl;
    }

    void searchBook(){
        int ISBN;

        cout<<"Enter ISBN to Search: ";
        cin>>ISBN;

        int index=hashFunction(ISBN);

        Node* book=table[index].search(ISBN);

        if(book==NULL){
            cout<<"Book Not Found!"<<endl;
            return;
        }

        cout<<"\nBook Found!"<<endl;
        cout<<"ISBN: "<<book->ISBN<<endl;
        cout<<"Title: "<<book->title<<endl;
        cout<<"Author: "<<book->author<<endl;
        cout<<"Quantity: "<<book->quantity<<endl;
    }

    void deleteBook(){
        int ISBN;

        cout<<"Enter ISBN to Delete: ";
        cin>>ISBN;

        int index=hashFunction(ISBN);

        table[index].remove(ISBN);
    }

    void updateBook(){
        int ISBN;

        cout<<"Enter ISBN to Update: ";
        cin>>ISBN;

        int index=hashFunction(ISBN);

        Node* book=table[index].search(ISBN);

        if(book==NULL){
            cout<<"Book Not Found!"<<endl;
            return;
        }

        cout<<"Enter New Title: ";
        cin.ignore();
        getline(cin,book->title);

        cout<<"Enter New Author: ";
        getline(cin,book->author);

        cout<<"Enter New Quantity: ";
        cin>>book->quantity;

        if(book->quantity<0){
            cout<<"Invalid Quantity!"<<endl;
            return;
        }

        cout<<"Book Updated Successfully!"<<endl;
    }

    void displayAllBooks(){
        cout<<"\n========== LIBRARY BOOKS =========="<<endl;

        bool empty=true;

        for(int i=0;i<SIZE;i++){
            if(!table[i].isEmpty()){
                empty=false;

                cout<<"\nHash Index ["<<i<<"]"<<endl;
                table[i].display();
            }
        }

        if(empty){
            cout<<"Library is Empty!"<<endl;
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
                cout<<"Books Stored";
                table[i].display();
            }

            cout<<endl;
        }
    }
};

int main(){
    HashMap library;
    int choice;

    do{
        cout<<"\n================================"<<endl;
        cout<<"      LIBRARY MANAGEMENT"<<endl;
        cout<<"================================"<<endl;

        cout<<"1. Add New Book"<<endl;
        cout<<"2. Search Book"<<endl;
        cout<<"3. Delete Book"<<endl;
        cout<<"4. Update Book"<<endl;
        cout<<"5. Display All Books"<<endl;
        cout<<"6. Display Hash Table"<<endl;
        cout<<"0. Exit"<<endl;

        cout<<"================================"<<endl;
        cout<<"Enter Your Choice: ";
        cin>>choice;

        switch(choice){
            case 1:
                library.addBook();
                break;

            case 2:
                library.searchBook();
                break;

            case 3:
                library.deleteBook();
                break;

            case 4:
                library.updateBook();
                break;

            case 5:
                library.displayAllBooks();
                break;

            case 6:
                library.displayHashTable();
                break;

            case 0:
                cout<<"\nLibrary System Closed!"<<endl;
                break;

            default:
                cout<<"Invalid Choice! Try Again."<<endl;
        }

    }while(choice!=0);

    return 0;
}

