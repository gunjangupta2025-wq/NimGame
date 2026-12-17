#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>

#define MAX_TRIES 6

// Function to draw the gallows and stick figure based on wrong guesses
void printHangman(int wrongGuesses) {
    printf("\n  +---+\n");
    printf("  |   |\n");

    switch (wrongGuesses) {
        case 0:
            printf("      |\n");
            printf("      |\n");
            printf("      |\n");
            break;
        case 1:
            printf("  O   |\n");
            printf("      |\n");
            printf("      |\n");
            break;
        case 2:
            printf("  O   |\n");
            printf("  |   |\n");
            printf("      |\n");
            break;
        case 3:
            printf("  O   |\n");
            printf(" /|   |\n");
            printf("      |\n");
            break;
        case 4:
            printf("  O   |\n");
            printf(" /|\\  |\n");
            printf("      |\n");
            break;
        case 5:
            printf("  O   |\n");
            printf(" /|\\  |\n");
            printf(" /    |\n");
            break;
        case 6:
            printf("  O   |\n");
            printf(" /|\\  |\n");
            printf(" / \\  |\n");
            break;
    }

    printf("      |\n");
    printf("=========\n\n");
}

int main() {
    // Word bank for random selection
    const char *wordBank[] = {
        "PROGRAMMING", "COMPUTER", "ALGORITHM", "FUNCTION",
        "VARIABLE", "COMPILER", "POINTER", "KEYBOARD"
    };
    int numWords = sizeof(wordBank) / sizeof(wordBank[0]);

    // Pick a random word
    srand(time(0));
    const char *secretWord = wordBank[rand() % numWords];
    int wordLen = strlen(secretWord);

    // Track revealed letters and previously guessed letters
    char displayWord[50];
    bool guessedLetters[26] = {false};
    int wrongGuesses = 0;
    int correctLetters = 0;
    char guess;

    // Initialize displayWord with underscores
    for (int i = 0; i < wordLen; i++) {
        displayWord[i] = '_';
    }
    displayWord[wordLen] = '\0';

    printf("==================================================\n");
    printf("                WELCOME TO HANGMAN                \n");
    printf("==================================================\n");
    printf("Rules: Guess the secret word one letter at a time.\n");
    printf("You have %d wrong guesses before the game ends!\n", MAX_TRIES);

    while (wrongGuesses < MAX_TRIES && correctLetters < wordLen) {
        printHangman(wrongGuesses);

        // Print current word progress (e.g., P _ O _ R _ M)
        printf("Word: ");
        for (int i = 0; i < wordLen; i++) {
            printf("%c ", displayWord[i]);
        }
        printf("\n");

        // Print letters already guessed
        printf("Guessed letters: ");
        for (int i = 0; i < 26; i++) {
            if (guessedLetters[i]) {
                printf("%c ", 'A' + i);
            }
        }
        printf("\n");

        // Prompt for input
        printf("Enter a letter: ");
        scanf(" %c", &guess); // Leading space skips leftover newlines
        while (getchar() != '\n'); // Clear extra characters if user typed a whole word

        guess = toupper(guess);

        // Validate input is an alphabet letter
        if (!isalpha(guess)) {
            printf("Invalid input! Please enter a letter (A-Z).\n");
            continue;
        }

        // Check if already guessed
        if (guessedLetters[guess - 'A']) {
            printf("You already guessed '%c'! Try a different letter.\n", guess);
            continue;
        }

        guessedLetters[guess - 'A'] = true;

        // Check if the guessed letter is in the secret word
        bool found = false;
        for (int i = 0; i < wordLen; i++) {
            if (secretWord[i] == guess) {
                displayWord[i] = guess;
                correctLetters++;
                found = true;
            }
        }

        if (found) {
            printf("Nice! '%c' is in the word.\n", guess);
        } else {
            wrongGuesses++;
            printf("Sorry, '%c' is not in the word. (%d/%d wrong guesses)\n", guess, wrongGuesses, MAX_TRIES);
        }
    }

    // Final board state and win/loss announcement
    printHangman(wrongGuesses);
    if (correctLetters == wordLen) {
        printf("==================================================\n");
        printf("CONGRATULATIONS! You guessed the word: %s\n", secretWord);
        printf("==================================================\n");
    } else {
        printf("==================================================\n");
        printf("GAME OVER! You ran out of guesses.\n");
        printf("The secret word was: %s\n", secretWord);
        printf("==================================================\n");
    }

    return 0;
}
