#include <iostream>
using namespace std;

char board[3][3];
char currentPlayer;

// Function to initialize the board
void initializeBoard() {
    char ch = '1';

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = ch++;
        }
    }

    currentPlayer = 'X';
}

// Function to display the board
void displayBoard() {
    cout << "\n";
    cout << "-------------\n";

    for (int i = 0; i < 3; i++) {
        cout << "| ";

        for (int j = 0; j < 3; j++) {
            cout << board[i][j] << " | ";
        }

        cout << "\n-------------\n";
    }

    cout << "\n";
}

// Function to check if move is valid
bool isValidMove(int choice) {
    int row = (choice - 1) / 3;
    int col = (choice - 1) % 3;

    if (board[row][col] != 'X' && board[row][col] != 'O') {
        return true;
    }

    return false;
}

// Function to make move
void makeMove(int choice) {
    int row = (choice - 1) / 3;
    int col = (choice - 1) % 3;

    board[row][col] = currentPlayer;
}

// Function to check winner
bool checkWinner() {

    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == currentPlayer &&
            board[i][1] == currentPlayer &&
            board[i][2] == currentPlayer) {
            return true;
        }
    }

    // Check columns
    for (int i = 0; i < 3; i++) {
        if (board[0][i] == currentPlayer &&
            board[1][i] == currentPlayer &&
            board[2][i] == currentPlayer) {
            return true;
        }
    }

    // Check diagonals
    if (board[0][0] == currentPlayer &&
        board[1][1] == currentPlayer &&
        board[2][2] == currentPlayer) {
        return true;
    }

    if (board[0][2] == currentPlayer &&
        board[1][1] == currentPlayer &&
        board[2][0] == currentPlayer) {
        return true;
    }

    return false;
}

// Function to check draw
bool checkDraw() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (board[i][j] != 'X' && board[i][j] != 'O') {
                return false;
            }
        }
    }

    return true;
}

// Function to switch player
void switchPlayer() {
    if (currentPlayer == 'X') {
        currentPlayer = 'O';
    } else {
        currentPlayer = 'X';
    }
}

// Main game function
void playGame() {
    int choice;

    while (true) {

        displayBoard();

        cout << "Player " << currentPlayer
             << ", enter your choice (1-9): ";
        cin >> choice;

        // Validate input
        if (choice < 1 || choice > 9) {
            cout << "Invalid choice! Try again.\n";
            continue;
        }

        if (!isValidMove(choice)) {
            cout << "Cell already occupied! Try again.\n";
            continue;
        }

        makeMove(choice);

        // Check winner
        if (checkWinner()) {
            displayBoard();
            cout << "🎉 Player " << currentPlayer
                 << " wins the game!\n";
            break;
        }

        // Check draw
        if (checkDraw()) {
            displayBoard();
            cout << "🤝 Game Draw!\n";
            break;
        }

        switchPlayer();
    }
}

int main() {

    char replay;

    do {
        initializeBoard();

        cout << "\n===== TIC TAC TOE GAME =====\n";

        playGame();

        cout << "\nDo you want to play again? (Y/N): ";
        cin >> replay;

    } while (replay == 'Y' || replay == 'y');

    cout << "\nThanks for playing!\n";

    return 0;
}