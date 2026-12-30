#include<iostream>
using namespace std;

class Node{
public:
    int orderID;
    string studentName;
    string foodItem;
    Node* next;

    Node(int id,string name,string food){
        orderID=id;
        studentName=name;
        foodItem=food;
        next=NULL;
    }
};
class CanteenQueue{
private:
    Node* front;
    Node* rear;
    int orderNo;

public:
    CanteenQueue(){
        front=rear=NULL;
        orderNo=1;
    }

    bool isEmpty(){
        return front==NULL;
    }

    void Enqueue(string name,string food){
        Node* newNode=new Node(orderNo++,name,food);

        if(isEmpty()){
            front=rear=newNode;
        }
        else{
            rear->next=newNode;
            rear=newNode;
        }

        cout<<"Order Placed Successfully!"<<endl;
        cout<<"Order ID: "<<newNode->orderID<<endl;
    }

    void Dequeue(){
        if(isEmpty()){
            cout<<"No Pending Orders!"<<endl;
            return;
        }

        Node* temp=front;

        cout<<"\nOrder Completed!"<<endl;
        cout<<"Order ID: "<<temp->orderID<<endl;
        cout<<"Student: "<<temp->studentName<<endl;
        cout<<"Food Item: "<<temp->foodItem<<endl;

        front=front->next;

        if(front==NULL){
            rear=NULL;
        }

        delete temp;
    }

    void GetFront(){
        if(isEmpty()){
            cout<<"No Pending Orders!"<<endl;
            return;
        }

        cout<<"\nNext Order:"<<endl;
        cout<<"Order ID: "<<front->orderID<<endl;
        cout<<"Student: "<<front->studentName<<endl;
        cout<<"Food Item: "<<front->foodItem<<endl;
    }

    void Display(){
        if(isEmpty()){
            cout<<"No Pending Orders!"<<endl;
            return;
        }

        Node* temp=front;

        cout<<"\n===== PENDING ORDERS ====="<<endl;

        while(temp!=NULL){
            cout<<"Order ID: "<<temp->orderID<<endl;
            cout<<"Student: "<<temp->studentName<<endl;
            cout<<"Food Item: "<<temp->foodItem<<endl;
            cout<<"----------------------"<<endl;

            temp=temp->next;
        }
    }

    ~CanteenQueue(){
        while(front!=NULL){
            Node* temp=front;
            front=front->next;
            delete temp;
        }

        rear=NULL;
    }
};

int main(){
    CanteenQueue q;
    int choice;
    string name,food;

    do{
        cout<<"\n===== UNIVERSITY CANTEEN ====="<<endl;
        cout<<"1. Place Order"<<endl;
        cout<<"2. Complete Order"<<endl;
        cout<<"3. Next Order"<<endl;
        cout<<"4. Display Pending Orders"<<endl;
        cout<<"5. Check Empty"<<endl;
        cout<<"0. Exit"<<endl;

        cout<<"Enter Choice: ";
        cin>>choice;

        switch(choice){
            case 1:
                cout<<"Enter Student Name: ";
                cin>>name;

                cout<<"Enter Food Item: ";
                cin>>food;

                q.Enqueue(name,food);
                break;

            case 2:
                q.Dequeue();
                break;

            case 3:
                q.GetFront();
                break;

            case 4:
                q.Display();
                break;

            case 5:
                cout<<(q.isEmpty()?"Queue is Empty":"Queue is Not Empty")<<endl;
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
