
#include<iostream>
using namespace std;

const int CAP=5;

class Parking{
    private:
        int cars[CAP];
        int front;
        int rear;
        int count;

    public:
        Parking(){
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

        void parkCar(int car){
            if(isFull()){
                cout<<"Parking Full"<<endl;
                return;
            }

            if(isEmpty()){
                front=0;
            }

            rear=(rear+1)%CAP;
            cars[rear]=car;
            count++;

            cout<<"Car "<<car<<" Parked Successfully"<<endl;
        }

        void removeCar(){
            if(isEmpty()){
                cout<<"Parking Empty"<<endl;
                return;
            }

            cout<<"Car "<<cars[front]<<" Removed"<<endl;

            if(count==1){
                front=-1;
                rear=-1;
            }
            else{
                front=(front+1)%CAP;
            }

            count--;
        }

        void nextCar(){
            if(isEmpty()){
                cout<<"No Cars Available"<<endl;
                return;
            }

            cout<<"First Car: "<<cars[front]<<endl;
        }

        void display(){
            if(isEmpty()){
                cout<<"Parking Empty"<<endl;
                return;
            }

            cout<<"Parked Cars: ";

            for(int i=0;i<count;i++){
                int index=(front+i)%CAP;
                cout<<cars[index]<<" ";
            }

            cout<<endl;
        }

        void availableSlots(){
            cout<<"Available Slots: "<<CAP-count<<endl;
        }
};

int main(){
    Parking p;
    int choice,car;

    do{
        cout<<"\n--- PARKING MANAGEMENT ---"<<endl;
        cout<<"1. Park Car"<<endl;
        cout<<"2. Remove Car"<<endl;
        cout<<"3. Next Car"<<endl;
        cout<<"4. Display Cars"<<endl;
        cout<<"5. Available Slots"<<endl;
        cout<<"6. Exit"<<endl;

        cout<<"Enter Choice: ";
        cin>>choice;

        switch(choice){
            case 1:
                cout<<"Enter Car Number: ";
                cin>>car;
                p.parkCar(car);
                break;

            case 2:
                p.removeCar();
                break;

            case 3:
                p.nextCar();
                break;

            case 4:
                p.display();
                break;

            case 5:
                p.availableSlots();
                break;

            case 6:
                cout<<"Exiting..."<<endl;
                break;

            default:
                cout<<"Invalid Choice"<<endl;
        }

    }while(choice!=6);

    return 0;
}

