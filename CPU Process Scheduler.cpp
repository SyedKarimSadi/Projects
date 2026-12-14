#include<iostream>
using namespace std;
const int CAP=5;

class CPU{
    private:
        int process[CAP];
        int front;
        int rear;
        int count;

    public:
        CPU(){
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

        void addProcess(int id){
            if(isFull()){
                cout<<"Process Queue Full"<<endl;
                return;
            }

            if(isEmpty()){
                front=0;
            }

            rear=(rear+1)%CAP;
            process[rear]=id;
            count++;

            cout<<"Process "<<id<<" Added"<<endl;
        }

        void execute(int quantum){
            if(isEmpty()){
                cout<<"No Processes Available"<<endl;
                return;
            }

            int remaining=process[front];

            cout<<"Executing Process "<<remaining<<endl;

            remaining=remaining-quantum;

            if(remaining<=0){
                cout<<"Process Completed"<<endl;
            }
            else{
                cout<<"Remaining Time: "<<remaining<<endl;

                if(count==1){
                    process[front]=remaining;
                }
                else{
                    front=(front+1)%CAP;
                    rear=(rear+1)%CAP;
                    process[rear]=remaining;
                }
            }
        }

        void display(){
            if(isEmpty()){
                cout<<"No Waiting Processes"<<endl;
                return;
            }

            cout<<"Waiting Processes: ";

            for(int i=0;i<count;i++){
                int index=(front+i)%CAP;
                cout<<process[index]<<" ";
            }

            cout<<endl;
        }
};
int main(){
    CPU cpu;
    int choice,id,quantum;

    do{
        cout<<"\n========= CPU PROCESS SCHEDULER ========="<<endl;
        cout<<"1. Add a Process"<<endl;
        cout<<"2. Execute a Process"<<endl;
        cout<<"3. Display Processes"<<endl;
        cout<<"4. Exit"<<endl;
        cout<<"========================================="<<endl;

        cout<<"Enter Choice: ";
        cin>>choice;

        switch(choice){
            case 1:
                cout<<"Enter Process Burst Time: ";
                cin>>id;
                cpu.addProcess(id);
                break;

            case 2:
                cout<<"Enter Time Quantum: ";
                cin>>quantum;

                if(quantum<=0){
                    cout<<"Invalid Quantum"<<endl;
                }
                else{
                    cpu.execute(quantum);
                }
                break;

            case 3:
                cpu.display();
                break;

            case 4:
                cout<<"Exiting..."<<endl;
                break;

            default:
                cout<<"Invalid Choice"<<endl;
        }

    }while(choice!=4);

    return 0;
}

