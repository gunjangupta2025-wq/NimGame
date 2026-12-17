#include <stdio.h>
#include <stdbool.h>

#define NUM_ROWS 4

// Function to print the centered pyramid of matchsticks with Row labels on the right
void printBoard(int rows[]) {
    int maxMatches = 7;
    printf("\n");

    for (int r = 0; r < NUM_ROWS; r++) {
        int count = rows[r];
        int leftPadding = (maxMatches - count) * 2;

        // 1. Print matchstick heads ('o')
        for (int s = 0; s < leftPadding; s++) printf(" ");
        for (int m = 0; m < count; m++) {
            printf(" o  ");
        }
        printf("\n");

        // 2. Print upper matchstick shafts ('|') + Row label on the right
        for (int s = 0; s < leftPadding; s++) printf(" ");
        for (int m = 0; m < count; m++) {
            printf(" |  ");
        }
        int rightPadding = (maxMatches - count) * 2;
        for (int s = 0; s < rightPadding; s++) printf(" ");
        printf("   [ Row %d ] (%d left)\n", r + 1, count);

        // 3. Print lower matchstick shafts ('|')
        for (int s = 0; s < leftPadding; s++) printf(" ");
        for (int m = 0; m < count; m++) {
            printf(" |  ");
        }
        printf("\n\n");
    }
}

// Function to count total remaining matchsticks
int totalMatches(int rows[]) {
    int total = 0;
    for (int i = 0; i < NUM_ROWS; i++) {
        total += rows[i];
    }
    return total;
}

int main() {
    int rows[NUM_ROWS] = {1, 3, 5, 7};
    int currentPlayer = 1;
    int chosenRow, removeCount;

    printf("============================================================\n");
    printf("                    GAME OF NIM (PYRAMID)                   \n");
    printf("============================================================\n");
    printf("RULES:\n");
    printf("1. Players take turns removing matchsticks from the board.\n");
    printf("2. On your turn, choose ONE row and remove at least 1 match.\n");
    printf("3. You can remove as many matches as you want from that row.\n");
    printf("4. MISERE RULE: You WIN if you leave the LAST match for\n");
    printf("   your opponent (the player forced to take the last match loses).\n");
    printf("============================================================\n");

    while (totalMatches(rows) > 1) {
        printBoard(rows);
        printf(">> Player %d's Turn <<\n", currentPlayer);

        // Validate row selection
        while (true) {
            printf("Select a row (1-%d): ", NUM_ROWS);
            if (scanf("%d", &chosenRow) != 1) {
                while (getchar() != '\n');
                continue;
            }
            if (chosenRow >= 1 && chosenRow <= NUM_ROWS && rows[chosenRow - 1] > 0) {
                break;
            }
            printf("Invalid row or that row is empty. Try again.\n");
        }

        // SMART CHECK 1: Skip asking for quantity if only 1 match is in the chosen row
        if (rows[chosenRow - 1] == 1) {
            removeCount = 1;
            printf("Only 1 match left in Row %d — automatically removing it!\n", chosenRow);
        } else {
            while (true) {
                printf("How many matches to remove from Row %d (1-%d)? ", chosenRow, rows[chosenRow - 1]);
                if (scanf("%d", &removeCount) != 1) {
                    while (getchar() != '\n');
                    continue;
                }
                if (removeCount >= 1 && removeCount <= rows[chosenRow - 1]) {
                    break;
                }
                printf("Invalid count. Choose between 1 and %d.\n", rows[chosenRow - 1]);
            }
        }

        // Remove the selected matchsticks
        rows[chosenRow - 1] -= removeCount;

        int remaining = totalMatches(rows);

        // SMART CHECK 2: End immediately if only 1 matchstick remains on the board
        if (remaining == 1) {
            int loser = (currentPlayer == 1) ? 2 : 1;
            printBoard(rows);
            printf("============================================================\n");
            printf("ONLY 1 MATCHSTICK REMAINS! Player %d is forced to take it.\n", loser);
            printf("CONGRATULATIONS! Player %d WINS!\n", currentPlayer);
            printf("============================================================\n");
            break;
        } 
        // Fallback check if the current player cleared the entire board themselves
        else if (remaining == 0) {
            int winner = (currentPlayer == 1) ? 2 : 1;
            printf("\n============================================================\n");
            printf("GAME OVER! Player %d took all remaining matchsticks.\n", currentPlayer);
            printf("CONGRATULATIONS! Player %d WINS!\n", winner);
            printf("============================================================\n");
            break;
        }

        // Switch turns
        currentPlayer = (currentPlayer == 1) ? 2 : 1;
    }

    return 0;
}
