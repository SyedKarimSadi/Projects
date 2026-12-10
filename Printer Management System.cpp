#include<iostream>
using namespace std;

const int CAP=5;

class Printer{
    private:
        int jobs[CAP];
        int front;
        int rear;

    public:
        Printer(){
            front=-1;
            rear=-1;
        }

        bool isEmpty(){
            return front==-1;
        }

        bool isFull(){
            return rear==CAP-1;
        }

        void addJob(int job){
            if(isFull()){
                cout<<"Printer Queue Full"<<endl;
                return;
            }

            if(isEmpty()){
                front=0;
            }

            rear++;
            jobs[rear]=job;

            cout<<"Print Job "<<job<<" added"<<endl;
        }

        void printJob(){
            if(isEmpty()){
                cout<<"No printing jobs"<<endl;
                return;
            }

            cout<<"Printing Job: "<<jobs[front]<<endl;

            if(front==rear){
                front=-1;
                rear=-1;
            }
            else{
                front++;
            }
        }

        void nextJob(){
            if(isEmpty()){
                cout<<"No pending jobs"<<endl;
                return;
            }

            cout<<"Next Job: "<<jobs[front]<<endl;
        }

        void display(){
            if(isEmpty()){
                cout<<"No pending jobs"<<endl;
                return;
            }

            cout<<"Pending Jobs: ";

            for(int i=front;i<=rear;i++){
                cout<<jobs[i]<<" ";
            }

            cout<<endl;
        }
};

int main(){
    Printer p;
    int choice,job;

    do{
        cout<<"\n--- PRINTER MANAGEMENT ---"<<endl;
        cout<<"1. Add Print Job"<<endl;
        cout<<"2. Print Next Job"<<endl;
        cout<<"3. Next Job"<<endl;
        cout<<"4. Display Jobs"<<endl;
        cout<<"5. Exit"<<endl;

        cout<<"Enter Choice: ";
        cin>>choice;

        switch(choice){
            case 1:
                cout<<"Enter Job ID: ";
                cin>>job;
                p.addJob(job);
                break;

            case 2:
                p.printJob();
                break;

            case 3:
                p.nextJob();
                break;

            case 4:
                p.display();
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

