#include <iostream>
using namespace std;

char board[3][3] = {
    {'1','2','3'},
    {'4','5','6'},
    {'7','8','9'}
};

char currentPlayer = 'X';

void displayBoard()
{
    cout << "\n";
    cout << " " << board[0][0] << " | " << board[0][1] << " | " << board[0][2] << endl;
    cout << "---|---|---" << endl;
    cout << " " << board[1][0] << " | " << board[1][1] << " | " << board[1][2] << endl;
    cout << "---|---|---" << endl;
    cout << " " << board[2][0] << " | " << board[2][1] << " | " << board[2][2] << endl;
    cout << "\n";
}

bool makeMove(int pos)
{
    int row = (pos - 1) / 3;
    int col = (pos - 1) % 3;

    if(board[row][col] != 'X' && board[row][col] != 'O')
    {
        board[row][col] = currentPlayer;
        return true;
    }

    return false;
}

bool checkWin()
{
    for(int i=0;i<3;i++)
    {
        if(board[i][0]==board[i][1] && board[i][1]==board[i][2])
            return true;

        if(board[0][i]==board[1][i] && board[1][i]==board[2][i])
            return true;
    }

    if(board[0][0]==board[1][1] && board[1][1]==board[2][2])
        return true;

    if(board[0][2]==board[1][1] && board[1][1]==board[2][0])
        return true;

    return false;
}

bool checkDraw()
{
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            if(board[i][j]!='X' && board[i][j]!='O')
                return false;
        }
    }
    return true;
}

void switchPlayer()
{
    if(currentPlayer=='X')
        currentPlayer='O';
    else
        currentPlayer='X';
}

void resetBoard()
{
    char ch='1';

    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            board[i][j]=ch++;
        }
    }

    currentPlayer='X';
}

int main()
{
    char replay;

    do
    {
        resetBoard();

        while(true)
        {
            displayBoard();

            int choice;
            cout<<"Player "<<currentPlayer<<" Enter Position (1-9): ";
            cin>>choice;

            if(choice<1 || choice>9)
            {
                cout<<"Invalid Position!\n";
                continue;
            }

            if(!makeMove(choice))
            {
                cout<<"Cell Already Occupied!\n";
                continue;
            }

            if(checkWin())
            {
                displayBoard();
                cout<<"Player "<<currentPlayer<<" Wins!\n";
                break;
            }

            if(checkDraw())
            {
                displayBoard();
                cout<<"Match Draw!\n";
                break;
            }

            switchPlayer();
        }

        cout<<"\nPlay Again? (Y/N): ";
        cin>>replay;

    }while(replay=='Y' || replay=='y');

    cout<<"Thank You for Playing!\n";

    return 0;
}
