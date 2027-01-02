#include<iostream>
using namespace std;

class Node{
public:
    int row;
    int col;
    char symbol;
    Node* next;

    Node(int r,int c,char s){
        row=r;
        col=c;
        symbol=s;
        next=NULL;
    }
};

class Stack{
private:
    Node* top;

public:
    Stack(){
        top=NULL;
    }

    bool isEmpty(){
        return top==NULL;
    }

    void Push(int r,int c,char s){
        Node* newNode=new Node(r,c,s);

        newNode->next=top;
        top=newNode;
    }

    Node* Pop(){
        if(isEmpty()){
            return NULL;
        }

        Node* temp=top;
        top=top->next;

        return temp;
    }

    ~Stack(){
        while(!isEmpty()){
            Node* temp=top;
            top=top->next;
            delete temp;
        }
    }
};

class TicTacToe{
private:
    char board[3][3];
    Stack moves;

    char currentPlayer;

public:
    TicTacToe(){
        currentPlayer='X';

        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                board[i][j]=' ';
            }
        }
    }

    void DisplayBoard(){
        cout<<"\n";

        for(int i=0;i<3;i++){
            cout<<" ";

            for(int j=0;j<3;j++){
                cout<<board[i][j];

                if(j<2){
                    cout<<" | ";
                }
            }

            cout<<endl;

            if(i<2){
                cout<<"-----------"<<endl;
            }
        }
    }

    void MakeMove(){
        int row,col;

        cout<<"Player "<<currentPlayer<<endl;
        cout<<"Enter Row (1-3): ";
        cin>>row;

        cout<<"Enter Column (1-3): ";
        cin>>col;

        row--;
        col--;

        if(row<0 || row>2 || col<0 || col>2){
            cout<<"Invalid Position!"<<endl;
            return;
        }

        if(board[row][col]!=' '){
            cout<<"Position Already Occupied!"<<endl;
            return;
        }

        board[row][col]=currentPlayer;

        moves.Push(row,col,currentPlayer);

        currentPlayer=(currentPlayer=='X')?'O':'X';
    }

    void UndoMove(){
        Node* temp=moves.Pop();

        if(temp==NULL){
            cout<<"No Move Available to Undo!"<<endl;
            return;
        }

        board[temp->row][temp->col]=' ';
        currentPlayer=temp->symbol;

        cout<<"Last Move Undone!"<<endl;

        delete temp;
    }

    bool CheckWin(){
        for(int i=0;i<3;i++){

            if(board[i][0]!=' ' &&
               board[i][0]==board[i][1] &&
               board[i][1]==board[i][2]){
                return true;
            }

            if(board[0][i]!=' ' &&
               board[0][i]==board[1][i] &&
               board[1][i]==board[2][i]){
                return true;
            }
        }

        if(board[0][0]!=' ' &&
           board[0][0]==board[1][1] &&
           board[1][1]==board[2][2]){
            return true;
        }

        if(board[0][2]!=' ' &&
           board[0][2]==board[1][1] &&
           board[1][1]==board[2][0]){
            return true;
        }

        return false;
    }

    bool CheckDraw(){
        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if(board[i][j]==' '){
                    return false;
                }
            }
        }

        return true;
    }

    void Play(){
        int choice;

        while(true){
            DisplayBoard();

            cout<<"\n1. Make Move"<<endl;
            cout<<"2. Undo Move"<<endl;
            cout<<"0. Exit"<<endl;

            cout<<"Enter Choice: ";
            cin>>choice;

            if(choice==0){
                cout<<"Game Ended!"<<endl;
                break;
            }

            if(choice==1){
                MakeMove();

                if(CheckWin()){
                    DisplayBoard();
                    cout<<"\nPlayer "<<(currentPlayer=='X'?'O':'X')
                        <<" Wins!"<<endl;
                    break;
                }

                if(CheckDraw()){
                    DisplayBoard();
                    cout<<"Game Draw!"<<endl;
                    break;
                }
            }
            else if(choice==2){
                UndoMove();
            }
            else{
                cout<<"Invalid Choice!"<<endl;
            }
        }
    }
};
int main(){
    TicTacToe game;

    cout<<"===== TIC TAC TOE GAME ====="<<endl;

    game.Play();

    return 0;
}

