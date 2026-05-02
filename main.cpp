/*
 Program: Ch7Pro3Ex18.cpp
 Programmer: Weslee Smith
 Date: May 2026
 Requirements:
Write a program that allows two players to play a game of tic-tac-toe.
Use a two-dimensional char array with three rows and three columns as the
game board. Each element of the array should be initialized with an
asterisk (*). The program should run a loop that does the following:

• Displays the contents of the board array.

• Allows player 1 to select a location on the board for an X. The program
should ask the user to enter the row and column numbers.

• Allows player 2 to select a location on the board for an O. The program
should ask the user to enter the row and column numbers.

• Determines whether a player has won, or a tie has occurred. If a player
has won, the program should declare that player the winner and end. If a
tie has occurred, the program should display an appropriate message and end.

Player 1 wins when there are three Xs in a row on the game board. The Xs
can appear in a row, in a column, or diagonally across the board. Player 2
wins when there are three Os in a row on the game board. The Os can appear
in a row, in a column, or diagonally across the board. A tie occurs when
all of the locations on the board are full, but there is no winner.

Outline:



*/

#include <iostream>
#include <string>
#include <limits>
using namespace std;

const int SIZE = 3;

// Function prototypes
void displayBoard(const char board[][SIZE]);
void playerMove(char board[][SIZE], char letter);
int inputValidate(int lowest, int highest);
bool checkWinner(const char board[][SIZE], char letter);

// Main
int main() {
    char board[SIZE][SIZE] = {
        {'*','*','*'},
        {'*','*','*'},
        {'*','*','*'}
    };

    string winner = "";

    displayBoard(board);

    for (int turn = 0; turn < 9; turn++) {
        char currentPlayer = (turn % 2 == 0) ? 'X' : 'O';

        cout << "Player " << (currentPlayer == 'X' ? "1" : "2") << "'s turn\n";
        playerMove(board, currentPlayer);
        displayBoard(board);

        if (checkWinner(board, currentPlayer)) {
            winner = (currentPlayer == 'X') ? "Player 1" : "Player 2";
            break;
        }
    }

    if (winner != "")
        cout << "Game Winner: " << winner << endl;
    else
        cout << "It's a draw!\n";

    return 0;
}

void displayBoard(const char board[][SIZE]) {
    cout << endl;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            cout << board[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
}

void playerMove(char board[][SIZE], char letter) {
    int row, col;

    while (true) {
        cout << "Enter row (1-3): ";
        row = inputValidate(1, 3);

        cout << "Enter column (1-3): ";
        col = inputValidate(1, 3);

        if (board[row - 1][col - 1] == '*') {
            board[row - 1][col - 1] = letter;
            break;
        } else {
            cout << "That spot is already taken. Try again.\n";
        }
    }
}

int inputValidate(int lowest, int highest) {
    int num;

    while (!(cin >> num) || num < lowest || num > highest) {
        cout << "Enter a number between " << lowest << " and " << highest << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    return num;
}

bool checkWinner(const char board[][SIZE], char letter) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == letter &&
            board[i][1] == letter &&
            board[i][2] == letter)
            return true;
    }

    for (int j = 0; j < SIZE; j++) {
        if (board[0][j] == letter &&
            board[1][j] == letter &&
            board[2][j] == letter)
            return true;
    }

    if (board[0][0] == letter &&
        board[1][1] == letter &&
        board[2][2] == letter)
        return true;

    if (board[0][2] == letter &&
        board[1][1] == letter &&
        board[2][0] == letter)
        return true;

    return false;
}