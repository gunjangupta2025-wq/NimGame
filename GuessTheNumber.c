#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int secretNumber, guess, attempts = 0;

    // Seed the random number generator using current time
    srand(time(0));
    secretNumber = (rand() % 100) + 1; // Generates a number between 1 and 100

    printf("==================================================\n");
    printf("            WELCOME TO GUESS THE NUMBER           \n");
    printf("==================================================\n");
    printf("I have picked a secret number between 1 and 100.\n");
    printf("Try to guess it in as few attempts as possible!\n\n");

    do {
        printf("Enter your guess (1-100): ");
        
        // Input validation to prevent infinite loops on non-numeric input
        if (scanf("%d", &guess) != 1) {
            printf("Invalid input! Please enter a valid number.\n");
            while (getchar() != '\n'); // Clear the input buffer
            continue;
        }

        if (guess < 1 || guess > 100) {
            printf("Out of range! Please pick a number between 1 and 100.\n");
            continue;
        }

        attempts++;

        if (guess > secretNumber) {
            printf("Too high! Try a smaller number.\n\n");
        } else if (guess < secretNumber) {
            printf("Too low! Try a larger number.\n\n");
        } else {
            printf("\n==================================================\n");
            printf("CONGRATULATIONS! You guessed %d in %d attempts!\n", secretNumber, attempts);
            printf("==================================================\n");
        }

    } while (guess != secretNumber);

    return 0;
}
