/* Author Dane Wilson
Program: my_wc - Word Count using Dynamic Memory Allocation 
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define INITIAL_BUFFER_SIZE 40
#define BUFFER_INCREMENT 40
#define INITIAL_WORD_LIST_SIZE 5
#define WORD_INCREMENT 5

// Structure to hold word frequency
typedef struct {
    char* word;
    int count;
} WordFreq;

void parseArguments(int argc, char* argv[], int* flags) {
    // Initialize flags
    *flags = 0;

    // Parse arguments
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-l") == 0)
            *flags |= 1;  // Set bit 0 for line count
        else if (strcmp(argv[i], "-c") == 0)
            *flags |= 2;  // Set bit 1 for char count
        else if (strcmp(argv[i], "-w") == 0)
            *flags |= 4;  // Set bit 2 for word count
        else if (strcmp(argv[i], "-f") == 0)
            *flags |= 8;  // Set bit 3 for word frequency
        else if (strcmp(argv[i], "-v") == 0)
            *flags |= 15; // Set bits 0-3 for all counts
        else if (strcmp(argv[i], "-h") == 0) {
            printf("Usage: my_wc [-h] [-l] [-c] [-w] [-f] [-d] [-v] [-a] [-p]\n");
            printf("-h -- display this help message\n");
            printf("-d -- debugging output to stderr\n");
            printf("-w -- word count (default with no options)\n");
            printf("-c -- character count\n");
            printf("-l -- line count\n");
            printf("-f -- word frequency\n");
            printf("-v -- output all word, line, character, and frequency\n");
            printf("-a -- report average word and line length\n");
            printf("-p -- do not include punctuation in words\n");
            exit(0);
        }
    }
}

void readAndProcessInput(int flags) {
    char* buffer = (char*)malloc(INITIAL_BUFFER_SIZE);
    int bufferSize = INITIAL_BUFFER_SIZE;
    int position = 0;
    WordFreq* wordList = (WordFreq*)malloc(INITIAL_WORD_LIST_SIZE * sizeof(WordFreq));
    int wordListSize = INITIAL_WORD_LIST_SIZE;
    int wordCount = 0;
    int lineCount = 0;
    int charCount = 0;

    int c;
    while ((c = getchar()) != EOF) {
        if (position >= bufferSize - 1) {
            bufferSize += BUFFER_INCREMENT;
            buffer = (char*)realloc(buffer, bufferSize);
            if (!buffer) {
                fprintf(stderr, "DEBUG    Failed to allocate memory\n");
                exit(1);
            }
        }
        buffer[position++] = (char)c;
        charCount++;

        if (c == '\n') {
            lineCount++;
        }

        // Process words
        if (isspace(c) || c == EOF) {
            buffer[position - 1] = '\0'; // Null terminate the word
            if (position > 1) {
                char* word = strdup(buffer);
                if (!word) {
                    fprintf(stderr, "DEBUG    Failed to allocate memory\n");
                    exit(1);
                }
                int found = 0;
                for (int i = 0; i < wordCount; i++) {
                    if (strcmp(wordList[i].word, word) == 0) {
                        wordList[i].count++;
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    if (wordCount >= wordListSize) {
                        wordListSize += WORD_INCREMENT;
                        wordList = (WordFreq*)realloc(wordList, wordListSize * sizeof(WordFreq));
                        if (!wordList) {
                            fprintf(stderr, "DEBUG    Failed to allocate memory\n");
                            exit(1);
                        }
                    }
                    wordList[wordCount].word = word;
                    wordList[wordCount].count = 1;
                    wordCount++;
                } else {
                    free(word);
                }
            }
            position = 0;
        }
    }

    // Output results
    if (flags & 1) {
        printf("line count : %d\n", lineCount);
    }
    if (flags & 2) {
        printf("char count : %d\n", charCount);
    }
    if (flags & 4) {
        printf("word count : %d\n", wordCount);
    }
    if (flags & 8) {
        printf("word frequency :\n");
        for (int i = 0; i < wordCount; i++) {
            printf("    %s : %d\n", wordList[i].word, wordList[i].count);
        }
    }

    // Clean up
    free(buffer);
    for (int i = 0; i < wordCount; i++) {
        free(wordList[i].word);
    }
    free(wordList);
}

int main(int argc, char* argv[]) {
    int flags;
    parseArguments(argc, argv, &flags);
    readAndProcessInput(flags);
    return 0;
}
