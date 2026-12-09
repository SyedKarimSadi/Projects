#include<iostream>
using namespace std;
const int CAP=5;

class BankQueue{
    private:
        int arr[CAP];
        int front;
        int rear;
    public:
        BankQueue(){
            front=-1;
            rear=-1;
        }

        bool isEmpty(){
            return front==-1;
        }

        bool isFull(){
            return rear==CAP-1;
        }
        void generateToken(int token){
            if(isFull()){
                cout<<"Queue is Full"<<endl;
                return;
            }

            if(isEmpty()){
                front=0;
            }

            rear++;
            arr[rear]=token;

            cout<<"Token "<<token<<" generated"<<endl;
        }
        void serveCustomer(){
            if(isEmpty()){
                cout<<"No customers waiting"<<endl;
                return;
            }

            cout<<"Serving Token: "<<arr[front]<<endl;

            if(front==rear){
                front=-1;
                rear=-1;
            }
            else{
                front++;
            }
        }
        void nextCustomer(){
            if(isEmpty()){
                cout<<"No customer waiting"<<endl;
                return;
            }

            cout<<"Next Token: "<<arr[front]<<endl;
        }
        void display(){
            if(isEmpty()){
                cout<<"Queue is Empty"<<endl;
                return;
            }

            cout<<"Waiting Tokens: ";

            for(int i=front;i<=rear;i++){
                cout<<arr[i]<<" ";
            }

            cout<<endl;
        }
};
int main(){
    BankQueue bank;
    int choice,token;

    do{
        cout<<"\n--- BANK TOKEN SYSTEM ---"<<endl;
        cout<<"1. Generate Token"<<endl;
        cout<<"2. Serve Customer"<<endl;
        cout<<"3. Next Customer"<<endl;
        cout<<"4. Display Queue"<<endl;
        cout<<"5. Exit"<<endl;

        cout<<"Enter Choice: ";
        cin>>choice;

        switch(choice){
            case 1:
                cout<<"Enter Token Number: ";
                cin>>token;
                bank.generateToken(token);
                break;
            case 2:
                bank.serveCustomer();
                break;
            case 3:
                bank.nextCustomer();
                break;
            case 4:
                bank.display();
                break;
            case 5:
                cout<<"Exiting..."<<endl;
                break;
            default:
                cout<<"Invalid Choice"<<endl;
        }
    }while(choice!=5);
    return 0;
}
