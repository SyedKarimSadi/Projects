#include<iostream>
#include<cstdlib>
#include<ctime>
using namespace std;

class Node{
public:
    int position;
    Node* next;

    Node(int pos){
        position=pos;
        next=NULL;
    }
};
class SnakeLadder{
private:
    Node* head;
    Node* tail;
    Node* player1;
    Node* player2;

    Node* GetNode(int pos){
        Node* temp=head;

        while(temp!=NULL){
            if(temp->position==pos){
                return temp;
            }
            temp=temp->next;
        }

        return NULL;
    }
    int CheckSnakeLadder(int pos){
        if(pos==4) return 14;
        if(pos==9) return 31;
        if(pos==17) return 7;
        if(pos==20) return 38;
        if(pos==28) return 84;
        if(pos==40) return 59;
        if(pos==51) return 67;
        if(pos==54) return 34;
        if(pos==62) return 19;
        if(pos==63) return 81;
        if(pos==64) return 60;
        if(pos==71) return 91;
        if(pos==87) return 24;
        if(pos==93) return 73;
        if(pos==95) return 75;
        if(pos==99) return 78;

        return pos;
    }
    void MovePlayer(Node*& player,int dice,int playerNo){
        int newPosition=player->position+dice;

        if(newPosition>100){
            cout<<"Cannot move! Need exact number to reach 100."<<endl;
            return;
        }

        player=GetNode(newPosition);

        cout<<"Player "<<playerNo<<" moved to "<<newPosition<<endl;

        int finalPosition=CheckSnakeLadder(newPosition);

        if(finalPosition!=newPosition){
            if(finalPosition>newPosition){
                cout<<"Ladder! Climbed to "<<finalPosition<<endl;
            }
            else{
                cout<<"Snake! Slid down to "<<finalPosition<<endl;
            }

            player=GetNode(finalPosition);
        }
    }

    void DisplayPositions(){
        cout<<"\nPlayer 1 Position: "<<player1->position<<endl;
        cout<<"Player 2 Position: "<<player2->position<<endl;
    }
public:
    SnakeLadder(){
        head=tail=NULL;

        for(int i=1;i<=100;i++){
            Node* newNode=new Node(i);

            if(head==NULL){
                head=tail=newNode;
            }
            else{
                tail->next=newNode;
                tail=newNode;
            }
        }

        player1=head;
        player2=head;
    }

    int RollDice(){
        return rand()%6+1;
    }
    void DisplayBoard(){
        cout<<"\n========== GAME BOARD ==========\n";

        for(int row=9;row>=0;row--){
            if(row%2==1){
                for(int col=9;col>=0;col--){
                    int pos=row*10+col+1;

                    if(player1->position==pos && player2->position==pos)
                        cout<<"P1/P2\t";
                    else if(player1->position==pos)
                        cout<<"P1\t";
                    else if(player2->position==pos)
                        cout<<"P2\t";
                    else
                        cout<<pos<<"\t";
                }
            }
            else{
                for(int col=0;col<10;col++){
                    int pos=row*10+col+1;

                    if(player1->position==pos && player2->position==pos)
                        cout<<"P1/P2\t";
                    else if(player1->position==pos)
                        cout<<"P1\t";
                    else if(player2->position==pos)
                        cout<<"P2\t";
                    else
                        cout<<pos<<"\t";
                }
            }

            cout<<endl;
        }
    }
    void Play(){
        int turn=1;
        int choice;

        while(player1->position!=100 && player2->position!=100){

            DisplayBoard();
            DisplayPositions();

            cout<<"\nPlayer "<<turn<<" Turn"<<endl;
            cout<<"1. Roll Dice"<<endl;
            cout<<"0. Exit Game"<<endl;
            cout<<"Enter Choice: ";
            cin>>choice;

            if(choice==0){
                cout<<"Game Ended!"<<endl;
                return;
            }

            if(choice!=1){
                cout<<"Invalid Choice!"<<endl;
                continue;
            }

            int dice=RollDice();

            cout<<"\nDice Number: "<<dice<<endl;

            if(turn==1){
                MovePlayer(player1,dice,1);
            }
            else{
                MovePlayer(player2,dice,2);
            }

            if(player1->position==100 || player2->position==100){
                break;
            }

            turn=(turn==1)?2:1;
        }

        DisplayBoard();

        cout<<"\n========== GAME OVER =========="<<endl;

        if(player1->position==100){
            cout<<"Player 1 Wins!"<<endl;
        }
        else{
            cout<<"Player 2 Wins!"<<endl;
        }
    }
    ~SnakeLadder(){
        while(head!=NULL){
            Node* temp=head;
            head=head->next;
            delete temp;
        }
    }
};
int main(){
    srand(time(0));

    SnakeLadder game;

    cout<<"================================"<<endl;
    cout<<"       SNAKE AND LADDER         "<<endl;
    cout<<"================================"<<endl;

    game.Play();

    return 0;
}

