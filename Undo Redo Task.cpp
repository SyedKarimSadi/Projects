
#include<iostream>
#include<string>
using namespace std;

class Node{
public:
    string data;
    Node* next;

    Node(string val){
        data=val;
        next=NULL;
    }
};
class LinkedList{
private:
    Node* head;
    Node* tail;

public:
    LinkedList(){
        head=tail=NULL;
    }

    bool isEmpty(){
        return(head==NULL);
    }

    void PushFront(string val){
        Node* newNode=new Node(val);

        if(isEmpty())
            head=tail=newNode;
        else{
            newNode->next=head;
            head=newNode;
        }
    }

    string PopFront(){
        if(isEmpty())
            return "";

        Node* temp=head;
        string val=temp->data;

        head=head->next;
        delete temp;

        if(head==NULL)
            tail=NULL;

        return val;
    }

    string Top(){
        if(isEmpty())
            return "";

        return head->data;
    }

    void Display(){
        if(isEmpty()){
            cout<<"No History Available!\n";
            return;
        }

        Node* temp=head;

        while(temp!=NULL){
            cout<<temp->data<<endl;
            temp=temp->next;
        }
    }

    void Clear(){
        while(!isEmpty())
            PopFront();
    }

    ~LinkedList(){
        Clear();
    }
};

class TextEditor{
private:
    string text;
    LinkedList undoStack;
    LinkedList redoStack;

public:
    TextEditor(){
        text="";
    }

    void WriteText(){
        cout<<"Enter Text: ";
        cin.ignore();
        getline(cin,text);

        undoStack.Clear();
        redoStack.Clear();

        cout<<"Text Written Successfully!\n";
    }

    void AddText(){
        string newText;

        cout<<"Enter Text to Add: ";
        cin.ignore();
        getline(cin,newText);

        undoStack.PushFront(text);
        redoStack.Clear();

        if(text!="")
            text=text+" ";

        text=text+newText;

        cout<<"Text Added Successfully!\n";
    }

    void Undo(){
        if(undoStack.isEmpty()){
            cout<<"Nothing to Undo!\n";
            return;
        }

        redoStack.PushFront(text);
        text=undoStack.PopFront();

        cout<<"Undo Successful!\n";
    }

    void Redo(){
        if(redoStack.isEmpty()){
            cout<<"Nothing to Redo!\n";
            return;
        }

        undoStack.PushFront(text);
        text=redoStack.PopFront();

        cout<<"Redo Successful!\n";
    }

    void DisplayText(){
        cout<<"\nCurrent Text:\n";
        cout<<text<<endl;
    }

    void DisplayUndoHistory(){
        cout<<"\n========== UNDO HISTORY ==========\n";
        undoStack.Display();
    }

    void ClearDocument(){
        undoStack.PushFront(text);
        redoStack.Clear();
        text="";

        cout<<"Document Cleared Successfully!\n";
    }
};
int main(){
    TextEditor editor;
    int choice;

    do{
        cout<<"\n========== UNDO REDO TEXT EDITOR ==========\n";
        cout<<"1. Write New Text\n";
        cout<<"2. Add Text\n";
        cout<<"3. Undo\n";
        cout<<"4. Redo\n";
        cout<<"5. Display Current Text\n";
        cout<<"6. Display Undo History\n";
        cout<<"7. Clear Document\n";
        cout<<"0. Exit\n";

        cout<<"\nEnter Choice: ";
        cin>>choice;

        switch(choice){
            case 1:
                editor.WriteText();
                break;

            case 2:
                editor.AddText();
                break;

            case 3:
                editor.Undo();
                break;

            case 4:
                editor.Redo();
                break;

            case 5:
                editor.DisplayText();
                break;

            case 6:
                editor.DisplayUndoHistory();
                break;

            case 7:
                editor.ClearDocument();
                break;

            case 0:
                cout<<"Exiting Text Editor...\n";
                break;

            default:
                cout<<"Invalid Choice!\n";
        }

    }while(choice!=0);
    return 0;
}

