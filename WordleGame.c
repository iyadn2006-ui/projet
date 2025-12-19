#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define WORD_LENGTH 5
#define MAX_ATTEMPTS 6
#define MAX_WORDS 1000 // Maximum number of words in the file

void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

void checkGuess(const char *secret, const char *guess, char *result) {
    int used[WORD_LENGTH] = {0};
    for (int i = 0; i < WORD_LENGTH; i++) {
        if (guess[i] == secret[i]) {
            result[i] = 'G'; // Correct letter and position
            used[i] = 1;
        } else {
            result[i] = '_'; // Default to incorrect
        }
    }
    for (int i = 0; i < WORD_LENGTH; i++) {
        if (result[i] == '_') {
            for (int j = 0; j < WORD_LENGTH; j++) {
                if (!used[j] && guess[i] == secret[j]) {
                    result[i] = 'Y'; // Correct letter, wrong position
                    used[j] = 1;
                    break;
                }
            }
        }
    }
}

const char* chooseSecretWordFromFile(const char *filename) {
    static char words[MAX_WORDS][WORD_LENGTH + 1];
    int wordCount = 0;

    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    while (fscanf(file, "%5s", words[wordCount]) == 1) {
        wordCount++;
        if (wordCount >= MAX_WORDS) {
            break;
        }
    }
    fclose(file);

    if (wordCount == 0) {
        fprintf(stderr, "No words found in the file.\n");
        exit(EXIT_FAILURE);
    }

    srand(time(NULL)); // Seed the random number generator
    int randomIndex = rand() % wordCount;

    return words[randomIndex];
}

int main() {
    const char *secretWord = chooseSecretWordFromFile("words.txt"); // Get the secret word from the file
    char guess[WORD_LENGTH + 1];
    char result[WORD_LENGTH + 1];
    int attempts = 0;

    printf("Welcome to Wordle!\n");
    printf("Guess the %d-letter word. You have %d attempts.\n", WORD_LENGTH, MAX_ATTEMPTS);

    while (attempts < MAX_ATTEMPTS) {
        printf("\nAttempt %d/%d: Enter your guess: ", attempts + 1, MAX_ATTEMPTS);
        scanf("%s", guess);

        if (strlen(guess) != WORD_LENGTH) {
            printf("Your guess must be %d letters long.\n", WORD_LENGTH);
            continue;
        }

        toUpperCase(guess);
        checkGuess(secretWord, guess, result);
        result[WORD_LENGTH] = '\0';

        printf("Result: %s\n", result);

        if (strcmp(guess, secretWord) == 0) {
            printf("Congratulations! You guessed the word!\n");
            return 0;
        }

        attempts++;
    }

    printf("\nYou've used all attempts. The word was: %s\n", secretWord);
    return 0;
}