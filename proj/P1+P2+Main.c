#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WORD_LENGTH 5
#define MAX_WORDS 5000

// Load dictionary words from the fixed file
int load_dictionary(char words[][WORD_LENGTH + 1]) {
    FILE* file = fopen("the_secret_words.txt", "r");
    if (!file) {
        printf("Error: Could not open the dictionary file.\n");
        return 0;
    }

    int count = 0;
    while (count < MAX_WORDS && fscanf(file, "%s", words[count]) == 1) {
        if (strlen(words[count]) == WORD_LENGTH)
            count++;
    }

    fclose(file);
    return count;
}

// Compare guess with target and produce feedback
void get_feedback(const char* guess, const char* target, char* feedback) {
    for (int i = 0; i < WORD_LENGTH; i++) {
        if (guess[i] == target[i]) {
            feedback[i] = 'C';  // correct position
        } else if (strchr(target, guess[i])) {
            feedback[i] = 'P';  // present but wrong position
        } else {
            feedback[i] = 'X';  // not in word
        }
    }
    feedback[WORD_LENGTH] = '\0';
}

// Validate if guess exists in dictionary
int is_valid_word(const char* guess, char words[][WORD_LENGTH + 1], int total) {
    for (int i = 0; i < total; i++) {
        if (strcmp(guess, words[i]) == 0)
            return 1;
    }
    return 0;
}

// Wordle Game (Part 1)
void play_wordle(char words[][WORD_LENGTH + 1], int total) {
    srand(time(NULL));
    const char* target = words[rand() % total];

    printf("\n--- Wordle Game ---\n");
    printf("Guess the 5-letter word! You have 6 tries.\n");

    char guess[WORD_LENGTH + 1];
    char feedback[WORD_LENGTH + 1];

    for (int attempt = 1; attempt <= 6; attempt++) {
        printf("\nAttempt %d: ", attempt);
        scanf("%s", guess);

        if (strlen(guess) != 5 || !is_valid_word(guess, words, total)) {
            printf("Invalid word. Try again.\n");
            attempt--;
            continue;
        }

        get_feedback(guess, target, feedback);
        printf("Feedback: %s\n", feedback);

        if (strcmp(guess, target) == 0) {
            printf("\n🎉 Congratulations! You found the word '%s'\n", target);
            return;
        }
    }

    printf("\n❌ Out of attempts! The word was: %s\n", target);
}

// Solver (Part 2)
void wordle_solver(char words[][WORD_LENGTH + 1], int total) {
    srand(time(NULL));
    const char* target = words[rand() % total];

    int possible[MAX_WORDS];
    for (int i = 0; i < total; i++)
        possible[i] = 1;

    printf("\n--- Wordle Solver ---\n");
    printf("Target word selected. Solver is starting...\n\n");

    char feedback[WORD_LENGTH + 1];
    int attempts = 0;

    while (1) {
        attempts++;

        // pick first possible word
        int guess_index = -1;
        for (int i = 0; i < total; i++) {
            if (possible[i]) {
                guess_index = i;
                break;
            }
        }

        if (guess_index == -1) {
            printf("No possible words left.\n");
            return;
        }

        char* guess = words[guess_index];
        get_feedback(guess, target, feedback);

        printf("Attempt %d: %s → %s\n", attempts, guess, feedback);

        if (strcmp(guess, target) == 0) {
            printf("\n🎉 Solver found the word '%s' in %d attempts!\n", target, attempts);
            return;
        }

        // remove impossible words
        for (int i = 0; i < total; i++) {
            if (possible[i]) {
                char temp_feedback[WORD_LENGTH + 1];
                get_feedback(words[i], guess, temp_feedback);

                if (strcmp(temp_feedback, feedback) != 0)
                    possible[i] = 0;
            }
        }
    }
}

// MAIN
int main() {
    char words[MAX_WORDS][WORD_LENGTH + 1];
    int total = load_dictionary(words);

    if (total == 0) {
        printf("Dictionary is empty or cannot be read.\n");
        return 1;
    }

    int choice;
    printf("Select mode:\n");
    printf("1. Play Wordle\n");
    printf("2. Wordle Solver\n");
    printf("Choice: ");
    scanf("%d", &choice);

    if (choice == 1)
        play_wordle(words, total);
    else if (choice == 2)
        wordle_solver(words, total);
    else
        printf("Invalid choice.\n");

    return 0;
}