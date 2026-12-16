#include<iostream>
#include<string>
using namespace std;

class Node{
public:
    int patientID;
    string name;
    int age;
    string disease;
    Node* left;
    Node* right;

    Node(int id,string n,int a,string d){
        patientID=id;
        name=n;
        age=a;
        disease=d;
        left=NULL;
        right=NULL;
    }
};
class PatientBST{
private:
    Node* root;

    Node* insert(Node* node,int id,string name,int age,string disease){
        if(node==NULL)
            return new Node(id,name,age,disease);

        if(id<node->patientID)
            node->left=insert(node->left,id,name,age,disease);
        else if(id>node->patientID)
            node->right=insert(node->right,id,name,age,disease);

        return node;
    }

    Node* search(Node* node,int id){
        if(node==NULL || node->patientID==id)
            return node;

        if(id<node->patientID)
            return search(node->left,id);

        return search(node->right,id);
    }

    Node* findMin(Node* node){
        while(node!=NULL && node->left!=NULL)
            node=node->left;

        return node;
    }

    Node* deletePatient(Node* node,int id){
        if(node==NULL)
            return NULL;

        if(id<node->patientID)
            node->left=deletePatient(node->left,id);

        else if(id>node->patientID)
            node->right=deletePatient(node->right,id);

        else
        {
            if(node->left==NULL)
            {
                Node* temp=node->right;
                delete node;
                return temp;
            }

            else if(node->right==NULL)
            {
                Node* temp=node->left;
                delete node;
                return temp;
            }

            Node* temp=findMin(node->right);

            node->patientID=temp->patientID;
            node->name=temp->name;
            node->age=temp->age;
            node->disease=temp->disease;

            node->right=deletePatient(node->right,temp->patientID);
        }

        return node;
    }

    void displayInorder(Node* node)
    {
        if(node==NULL)
            return;

        displayInorder(node->left);

        cout<<"\nPatient ID: "<<node->patientID;
        cout<<"\nName: "<<node->name;
        cout<<"\nAge: "<<node->age;
        cout<<"\nDisease: "<<node->disease<<"\n";

        displayInorder(node->right);
    }

    void countPatients(Node* node,int& count)
    {
        if(node==NULL)
            return;

        count++;

        countPatients(node->left,count);
        countPatients(node->right,count);
    }

    void displayRange(Node* node,int low,int high,int& count)
    {
        if(node==NULL)
            return;

        if(node->patientID>low)
            displayRange(node->left,low,high,count);

        if(node->patientID>=low && node->patientID<=high)
        {
            cout<<"\nID: "<<node->patientID;
            cout<<" | Name: "<<node->name;
            cout<<" | Age: "<<node->age;
            cout<<" | Disease: "<<node->disease<<"\n";

            count++;
        }

        if(node->patientID<high)
            displayRange(node->right,low,high,count);
    }

public:
    PatientBST()
    {
        root=NULL;
    }

    void addPatient()
    {
        int id,age;
        string name,disease;

        cout<<"Enter Patient ID: ";
        cin>>id;

        if(search(root,id)!=NULL)
        {
            cout<<"Patient ID already exists!\n";
            return;
        }

        cout<<"Enter Patient Name: ";
        cin.ignore();
        getline(cin,name);

        cout<<"Enter Age: ";
        cin>>age;

        cout<<"Enter Disease: ";
        cin.ignore();
        getline(cin,disease);

        root=insert(root,id,name,age,disease);

        cout<<"Patient added successfully!\n";
    }

    void searchPatient()
    {
        int id;

        cout<<"Enter Patient ID: ";
        cin>>id;

        Node* result=search(root,id);

        if(result==NULL)
        {
            cout<<"Patient not found!\n";
            return;
        }

        cout<<"\nPatient Found!";
        cout<<"\nPatient ID: "<<result->patientID;
        cout<<"\nName: "<<result->name;
        cout<<"\nAge: "<<result->age;
        cout<<"\nDisease: "<<result->disease<<"\n";
    }

    void removePatient()
    {
        int id;

        cout<<"Enter Patient ID to delete: ";
        cin>>id;

        if(search(root,id)==NULL)
        {
            cout<<"Patient not found!\n";
            return;
        }

        root=deletePatient(root,id);

        cout<<"Patient deleted successfully!\n";
    }

    void displayAll()
    {
        if(root==NULL)
        {
            cout<<"No patient records available!\n";
            return;
        }

        cout<<"\n===== ALL PATIENT RECORDS =====\n";
        displayInorder(root);
    }

    void showMinimum()
    {
        Node* temp=findMin(root);

        if(temp==NULL)
        {
            cout<<"No patient records available!\n";
            return;
        }

        cout<<"Minimum Patient ID: "<<temp->patientID;
        cout<<"\nName: "<<temp->name<<"\n";
    }

    void showMaximum()
    {
        if(root==NULL)
        {
            cout<<"No patient records available!\n";
            return;
        }

        Node* temp=root;

        while(temp->right!=NULL)
            temp=temp->right;

        cout<<"Maximum Patient ID: "<<temp->patientID;
        cout<<"\nName: "<<temp->name<<"\n";
    }

    void totalPatients()
    {
        int count=0;

        countPatients(root,count);

        cout<<"Total Patients: "<<count<<"\n";
    }

    void patientsInRange()
    {
        int low,high;
        int count=0;

        cout<<"Enter Starting Patient ID: ";
        cin>>low;

        cout<<"Enter Ending Patient ID: ";
        cin>>high;

        if(low>high)
        {
            cout<<"Invalid Range!\n";
            return;
        }

        displayRange(root,low,high,count);

        if(count==0)
            cout<<"No patients found in this range!\n";
    }
};

int main()
{
    PatientBST hospital;
    int choice;

    do
    {
        cout<<"\n========== HOSPITAL PATIENT MANAGEMENT ==========\n";
        cout<<"1. Add Patient\n";
        cout<<"2. Search Patient\n";
        cout<<"3. Delete Patient\n";
        cout<<"4. Display All Patients\n";
        cout<<"5. Find Minimum Patient ID\n";
        cout<<"6. Find Maximum Patient ID\n";
        cout<<"7. Count Total Patients\n";
        cout<<"8. Display Patients in ID Range\n";
        cout<<"0. Exit\n";

        cout<<"\nEnter Choice: ";
        cin>>choice;

        switch(choice)
        {
            case 1:
                hospital.addPatient();
                break;

            case 2:
                hospital.searchPatient();
                break;

            case 3:
                hospital.removePatient();
                break;

            case 4:
                hospital.displayAll();
                break;

            case 5:
                hospital.showMinimum();
                break;

            case 6:
                hospital.showMaximum();
                break;

            case 7:
                hospital.totalPatients();
                break;

            case 8:
                hospital.patientsInRange();
                break;

            case 0:
                cout<<"Exiting Hospital Management System...\n";
                break;

            default:
                cout<<"Invalid Choice!\n";
        }

    }while(choice!=0);

    return 0;
}

