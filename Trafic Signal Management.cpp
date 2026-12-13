#include<iostream>
using namespace std;
const int CAP=5;

class Traffic{
    private:
        int signals[CAP];
        int front;
        int rear;
        int count;

    public:
        Traffic(){
            front=-1;
            rear=-1;
            count=0;
        }

        bool isEmpty(){
            return count==0;
        }

        bool isFull(){
            return count==CAP;
        }

        void addSignal(int id){
            if(isFull()){
                cout<<"Signal List Full"<<endl;
                return;
            }

            if(isEmpty()){
                front=0;
            }

            rear=(rear+1)%CAP;
            signals[rear]=id;
            count++;

            cout<<"Signal "<<id<<" Added"<<endl;
        }

        void activateNext(){
            if(isEmpty()){
                cout<<"No Traffic Signals"<<endl;
                return;
            }

            cout<<"Green Signal: "<<signals[front]<<endl;

            front=(front+1)%CAP;
            rear=(rear+1)%CAP;
        }

        void currentSignal(){
            if(isEmpty()){
                cout<<"No Signals Available"<<endl;
                return;
            }

            cout<<"Current Signal: "<<signals[front]<<endl;
        }

        void display(){
            if(isEmpty()){
                cout<<"No Signals Available"<<endl;
                return;
            }

            cout<<"Traffic Signals: ";

            for(int i=0;i<count;i++){
                int index=(front+i)%CAP;
                cout<<signals[index]<<" ";
            }

            cout<<endl;
        }
};

int main(){
    Traffic t;
    int choice,id;

    do{
        cout<<"\n--- TRAFFIC SIGNAL SYSTEM ---"<<endl;
        cout<<"1. Add Signal"<<endl;
        cout<<"2. Activate Next Signal"<<endl;
        cout<<"3. Current Signal"<<endl;
        cout<<"4. Display Signals"<<endl;
        cout<<"5. Exit"<<endl;

        cout<<"Enter Choice: ";
        cin>>choice;

        switch(choice){
            case 1:
                cout<<"Enter Signal ID: ";
                cin>>id;
                t.addSignal(id);
                break;

            case 2:
                t.activateNext();
                break;

            case 3:
                t.currentSignal();
                break;

            case 4:
                t.display();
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

