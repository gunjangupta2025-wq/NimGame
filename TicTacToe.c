#include <stdio.h>
#include <stdbool.h>

// Function to draw the 3x3 ASCII board
void printBoard(char board[]) {
    printf("\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c  \n", board[0], board[1], board[2]);
    printf("_____|_____|_____\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c  \n", board[3], board[4], board[5]);
    printf("_____|_____|_____\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c  \n", board[6], board[7], board[8]);
    printf("     |     |     \n\n");
}

// Function to check all 8 winning lines (rows, columns, diagonals)
bool checkWin(char board[], char mark) {
    int winPatterns[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, // Rows
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, // Columns
        {0, 4, 8}, {2, 4, 6}             // Diagonals
    };

    for (int i = 0; i < 8; i++) {
        if (board[winPatterns[i][0]] == mark &&
            board[winPatterns[i][1]] == mark &&
            board[winPatterns[i][2]] == mark) {
            return true;
        }
    }
    return false;
}

int main() {
    char board[9] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
    int currentPlayer = 1;
    int choice;
    int moves = 0;

    printf("==================================================\n");
    printf("              WELCOME TO TIC-TAC-TOE              \n");
    printf("==================================================\n");
    printf("Rules: Player 1 is (X) and Player 2 is (O).\n");
    printf("Enter a number (1-9) to place your mark on the grid.\n");

    while (moves < 9) {
        printBoard(board);
        char mark = (currentPlayer == 1) ? 'X' : 'O';
        printf("Player %d (%c), choose a position (1-9): ", currentPlayer, mark);

        // Input validation for numeric entry
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number between 1 and 9.\n");
            while (getchar() != '\n'); // Clear invalid input buffer
            continue;
        }

        // Check if position is within bounds and not already taken
        if (choice < 1 || choice > 9 || board[choice - 1] == 'X' || board[choice - 1] == 'O') {
            printf("Invalid move or spot already taken! Try again.\n");
            continue;
        }

        // Place the player's mark and increment move counter
        board[choice - 1] = mark;
        moves++;

        // Check if the current move won the game
        if (checkWin(board, mark)) {
            printBoard(board);
            printf("==================================================\n");
            printf("CONGRATULATIONS! Player %d (%c) WINS!\n", currentPlayer, mark);
            printf("==================================================\n");
            return 0;
        }

        // Switch players
        currentPlayer = (currentPlayer == 1) ? 2 : 1;
    }

    // If 9 moves pass with no winner, declare a draw
    printBoard(board);
    printf("==================================================\n");
    printf("GAME OVER! It's a DRAW!\n");
    printf("==================================================\n");

    return 0;
}
