#include<iostream>
#include<string>
using namespace std;

const int CAP=100;

class MaxHeap{
private:
    int patientID[CAP];
    string name[CAP];
    int priority[CAP];
    int size;

    void swap(int i,int j){
        int tempID=patientID[i];
        patientID[i]=patientID[j];
        patientID[j]=tempID;

        string tempName=name[i];
        name[i]=name[j];
        name[j]=tempName;

        int tempPriority=priority[i];
        priority[i]=priority[j];
        priority[j]=tempPriority;
    }

    int getParent(int index){
        return (index-1)/2;
    }

    int getLeftChild(int index){
        return 2*index+1;
    }

    int getRightChild(int index){
        return 2*index+2;
    }

    void HeapifyUp(int index){
        while(index>0){
            int parent=getParent(index);

            if(priority[index]>priority[parent]){
                swap(index,parent);
                index=parent;
            }
            else{
                break;
            }
        }
    }

    void HeapifyDown(int index){
        while(true){
            int largest=index;

            int left=getLeftChild(index);
            int right=getRightChild(index);

            if(left<size && priority[left]>priority[largest]){
                largest=left;
            }

            if(right<size && priority[right]>priority[largest]){
                largest=right;
            }

            if(largest!=index){
                swap(index,largest);
                index=largest;
            }
            else{
                break;
            }
        }
    }

    int findPatient(int id){
        for(int i=0;i<size;i++){
            if(patientID[i]==id){
                return i;
            }
        }
        return -1;
    }

public:
    MaxHeap(){
        size=0;
    }

    bool isEmpty(){
        return size==0;
    }

    bool isFull(){
        return size==CAP;
    }

    void insertPatient(){
        if(isFull()){
            cout<<"Heap is full!"<<endl;
            return;
        }

        int id,p;

        cout<<"Enter Patient ID: ";
        cin>>id;

        if(findPatient(id)!=-1){
            cout<<"Patient ID already exists!"<<endl;
            return;
        }

        cout<<"Enter Patient Name: ";
        cin.ignore();
        getline(cin,name[size]);

        cout<<"Enter Priority (1-10): ";
        cin>>p;

        if(p<1 || p>10){
            cout<<"Invalid priority!"<<endl;
            return;
        }

        patientID[size]=id;
        priority[size]=p;

        HeapifyUp(size);
        size++;

        cout<<"Patient added successfully!"<<endl;
    }

    void viewHighestPriority(){
        if(isEmpty()){
            cout<<"No patients available!"<<endl;
            return;
        }

        cout<<"\nHighest Priority Patient"<<endl;
        cout<<"Patient ID: "<<patientID[0]<<endl;
        cout<<"Name: "<<name[0]<<endl;
        cout<<"Priority: "<<priority[0]<<endl;
    }

    void removeMax(){
        if(isEmpty()){
            cout<<"No patients available!"<<endl;
            return;
        }

        cout<<"\nPatient Attended:"<<endl;
        cout<<"Patient ID: "<<patientID[0]<<endl;
        cout<<"Name: "<<name[0]<<endl;
        cout<<"Priority: "<<priority[0]<<endl;

        patientID[0]=patientID[size-1];
        name[0]=name[size-1];
        priority[0]=priority[size-1];

        size--;

        if(size>0){
            HeapifyDown(0);
        }
    }

    void searchPatient(){
        if(isEmpty()){
            cout<<"No patients available!"<<endl;
            return;
        }

        int id;

        cout<<"Enter Patient ID to search: ";
        cin>>id;

        int index=findPatient(id);

        if(index==-1){
            cout<<"Patient not found!"<<endl;
        }
        else{
            cout<<"\nPatient Found!"<<endl;
            cout<<"Patient ID: "<<patientID[index]<<endl;
            cout<<"Name: "<<name[index]<<endl;
            cout<<"Priority: "<<priority[index]<<endl;
        }
    }

    void updatePriority(){
        if(isEmpty()){
            cout<<"No patients available!"<<endl;
            return;
        }

        int id,newPriority;

        cout<<"Enter Patient ID: ";
        cin>>id;

        int index=findPatient(id);

        if(index==-1){
            cout<<"Patient not found!"<<endl;
            return;
        }

        cout<<"Enter New Priority (1-10): ";
        cin>>newPriority;

        if(newPriority<1 || newPriority>10){
            cout<<"Invalid priority!"<<endl;
            return;
        }

        int oldPriority=priority[index];

        priority[index]=newPriority;

        if(newPriority>oldPriority){
            HeapifyUp(index);
        }
        else if(newPriority<oldPriority){
            HeapifyDown(index);
        }

        cout<<"Priority updated successfully!"<<endl;
    }

    void display(){
        if(isEmpty()){
            cout<<"No patients available!"<<endl;
            return;
        }

        cout<<"\nPatient Records (Heap Array)"<<endl;

        for(int i=0;i<size;i++){
            cout<<"\nPatient ID: "<<patientID[i]<<endl;
            cout<<"Name: "<<name[i]<<endl;
            cout<<"Priority: "<<priority[i]<<endl;
        }
    }

    void totalPatients(){
        cout<<"Total Patients: "<<size<<endl;
    }
};

int main(){
    MaxHeap h;
    int choice;

    do{
        cout<<"\n===== Hospital Emergency Management ====="<<endl;
        cout<<"1. Add Patient"<<endl;
        cout<<"2. View Highest Priority Patient"<<endl;
        cout<<"3. Attend Patient"<<endl;
        cout<<"4. Search Patient"<<endl;
        cout<<"5. Update Patient Priority"<<endl;
        cout<<"6. Display All Patients"<<endl;
        cout<<"7. Total Patients"<<endl;
        cout<<"0. Exit"<<endl;

        cout<<"Enter Choice: ";
        cin>>choice;

        switch(choice){
            case 1:
                h.insertPatient();
                break;

            case 2:
                h.viewHighestPriority();
                break;

            case 3:
                h.removeMax();
                break;

            case 4:
                h.searchPatient();
                break;

            case 5:
                h.updatePriority();
                break;

            case 6:
                h.display();
                break;

            case 7:
                h.totalPatients();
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

