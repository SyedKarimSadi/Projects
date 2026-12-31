#include<iostream>
using namespace std;

class Node{
public:
    string songName;
    Node* next;

    Node(string name){
        songName=name;
        next=NULL;
    }
};
class MusicStack{
private:
    Node* top;

public:
    MusicStack(){
        top=NULL;
    }

    bool isEmpty(){
        return top==NULL;
    }

    void Push(string name){
        Node* newNode=new Node(name);

        newNode->next=top;
        top=newNode;

        cout<<"Song Played: "<<name<<endl;
    }

    void Pop(){
        if(isEmpty()){
            cout<<"No Recently Played Songs!"<<endl;
            return;
        }

        Node* temp=top;

        cout<<"Removed Song: "<<temp->songName<<endl;

        top=top->next;

        delete temp;
    }

    void Top(){
        if(isEmpty()){
            cout<<"Playlist is Empty!"<<endl;
            return;
        }

        cout<<"Most Recently Played: "<<top->songName<<endl;
    }

    void Display(){
        if(isEmpty()){
            cout<<"Playlist is Empty!"<<endl;
            return;
        }

        Node* temp=top;

        cout<<"\nRecently Played Songs:"<<endl;

        while(temp!=NULL){
            cout<<temp->songName<<endl;
            temp=temp->next;
        }
    }

    ~MusicStack(){
        while(top!=NULL){
            Node* temp=top;
            top=top->next;
            delete temp;
        }
    }
};
int main(){
    MusicStack s;
    int choice;
    string name;

    do{
        cout<<"\n===== MUSIC HISTORY ====="<<endl;
        cout<<"1. Play Song"<<endl;
        cout<<"2. Remove Recent Song"<<endl;
        cout<<"3. Show Recent Song"<<endl;
        cout<<"4. Display History"<<endl;
        cout<<"5. Check Empty"<<endl;
        cout<<"0. Exit"<<endl;

        cout<<"Enter Choice: ";
        cin>>choice;

        switch(choice){
            case 1:
                cout<<"Enter Song Name: ";
                cin>>name;
                s.Push(name);
                break;

            case 2:
                s.Pop();
                break;

            case 3:
                s.Top();
                break;

            case 4:
                s.Display();
                break;

            case 5:
                cout<<(s.isEmpty()?"Stack is Empty":"Stack is Not Empty")<<endl;
                break;

            case 0:
                cout<<"Program Ended!"<<endl;
                break;

            default:
                cout<<"Invalid Choice!"<<endl;
        }

    }while(choice!=0);

    return 0;
}
