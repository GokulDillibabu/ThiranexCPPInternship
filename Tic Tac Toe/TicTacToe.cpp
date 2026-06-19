#include <iostream>
using namespace std;

char board[3][3] =
{
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'}
};

char currentPlayer = 'X';

void displayBoard()
{
    cout << "\n";

    for(int i = 0; i < 3; i++)
    {
        cout << " ";

        for(int j = 0; j < 3; j++)
        {
            cout << board[i][j];

            if(j < 2)
            {
                cout << " | ";
            }
        }

        cout << endl;

        if(i < 2)
        {
            cout << "---|---|---" << endl;
        }
    }

    cout << endl;
}

bool makeMove(int choice)
{
    int row = (choice - 1) / 3;
    int col = (choice - 1) % 3;

    if(board[row][col] != 'X' &&
       board[row][col] != 'O')
    {
        board[row][col] = currentPlayer;
        return true;
    }

    return false;
}

bool checkWinner()
{
    // Rows
    for(int i = 0; i < 3; i++)
    {
        if((board[i][0] == 'X' || board[i][0] == 'O') &&
           board[i][0] == board[i][1] &&
           board[i][1] == board[i][2])
        {
            return true;
        }
    }

    // Columns
    for(int i = 0; i < 3; i++)
    {
        if((board[0][i] == 'X' || board[0][i] == 'O') &&
           board[0][i] == board[1][i] &&
           board[1][i] == board[2][i])
        {
            return true;
        }
    }

    // Main Diagonal
    if((board[0][0] == 'X' || board[0][0] == 'O') &&
       board[0][0] == board[1][1] &&
       board[1][1] == board[2][2])
    {
        return true;
    }

    // Other Diagonal
    if((board[0][2] == 'X' || board[0][2] == 'O') &&
       board[0][2] == board[1][1] &&
       board[1][1] == board[2][0])
    {
        return true;
    }

    return false;
}

bool checkDraw()
{
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            if(board[i][j] != 'X' &&
               board[i][j] != 'O')
            {
                return false;
            }
        }
    }

    return true;
}

int main()
{
    int choice;

    while(true)
    {
        displayBoard();

        cout << "Player "
             << currentPlayer
             << " Enter Position (1-9) or 0 to Exit: ";

        cin >> choice;

        if(choice == 0)
        {
            cout << "\nGame Exited Successfully!\n";
            break;
        }

        if(choice < 1 || choice > 9)
        {
            cout << "\nInvalid Position!\n";
            continue;
        }

        if(!makeMove(choice))
        {
            cout << "\nPosition Already Taken!\n";
            continue;
        }

        if(checkWinner())
        {
            displayBoard();

            cout << "\nPlayer "
                 << currentPlayer
                 << " Wins!\n";

            break;
        }

        if(checkDraw())
        {
            displayBoard();

            cout << "\nGame Draw!\n";

            break;
        }

        if(currentPlayer == 'X')
        {
            currentPlayer = 'O';
        }
        else
        {
            currentPlayer = 'X';
        }
    }

    return 0;
}