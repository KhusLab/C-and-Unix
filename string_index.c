/*
Author: Dane Wilson
Program: string_index.c
About: accepts up to 2048 characters from stdin and emit a report summarizing all unique words in the input.
*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 2048
#define MAX_WORDS 1000
#define WORD_LENGTH_MAX 100

struct WordIndex {
    int begin;
    int length;
    int count;
};

// Function prototypes
void populateBuffer(char buffer[]);
void indexBuffer(char buffer[], struct WordIndex index[]);
void emitReport(char buffer[], struct WordIndex index[]);

int main(void) {
    char buffer[BUFFER_SIZE];
    struct WordIndex index[MAX_WORDS] = {0};

    populateBuffer(buffer);
    indexBuffer(buffer, index);
    emitReport(buffer, index);

    return 0;
}

/*
Populates the buffer with input from stdin, up to BUFFER_SIZE characters.
Arguments: buffer -  the character array buffer to populate
*/
void populateBuffer(char buffer[]) {
    int i = 0;
    int c;

    while ((c = getchar()) != EOF && i < BUFFER_SIZE - 1) {
        // Check for null character
        if (c == '\0') {
    continue;
} else {
    buffer[i++] = c;
    }
}
    buffer[i] = '\0';
}

/*
Indexes unique words in the buffer.
Arguments: buffer - the character array buffer containing input
           index - array of WordIndex struct to store word information
*/
void indexBuffer(char buffer[], struct WordIndex index[]) {
    int i = 0, word_count = 0;
    int word_begin = 0;
    char word[WORD_LENGTH_MAX];
    int word_length = 0;

    while (buffer[i] != '\0') {
        if (!isspace(buffer[i])) {
            word[word_length++] = buffer[i];
        } else if (word_length > 0) {
            word[word_length] = '\0';

            int found = 0;
            for (int j = 0; j < word_count; j++) {
                if (strcmp(word, &buffer[index[j].begin]) == 0) {
                    index[j].count++;
                    found = 1;
                    break;
                }
            }

            if (!found) {
                index[word_count].begin = word_begin;
                index[word_count].length = word_length;
                index[word_count].count = 1;
                word_count++;
            }

            word_length = 0;
        }
        if (!isspace(buffer[i])) {
            if (word_length == 0) {
                word_begin = i;
            }
        }
        i++;
    }
}


/*
Emits a report summarizing the unique words in the buffer.
Arguments: buffer - the character array buffer containing input
           index - array of WordIndex struct containing word information
Return: None
*/
void emitReport(char buffer[], struct WordIndex index[]) {
    printf("BEGIN     LENGTH    COUNT     WORD\n");
    int total_bytes_processed = 0;
    int total_unique_words = 0;
    int total_words_found = 0;

    for (int i = 0; index[i].count != 0 && i < MAX_WORDS; i++) {
        printf("%-10d%-10d%-10d%-10s\n", index[i].begin, index[i].length, index[i].count, &buffer[index[i].begin]);
        total_bytes_processed += index[i].length;
        total_unique_words++;
        total_words_found += index[i].count;
    }

    printf("Total bytes processed: %d\n", total_bytes_processed);
    printf("Total Unique Words: %d\n", total_unique_words);
    printf("Total words found: %d\n", total_words_found);
}
/*
#include <stdio.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 2048
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

struct Word {
    int begin;
    int length;
    int count;
};

void populateBuffer(char buffer[]) {
    int c;
    int i = 0;
    while ((c = getchar()) != EOF && i < MAX_BUFFER_SIZE - 1) {
        buffer[i++] = c;
    }
    buffer[i] = '\0';
}

int isSpaceOrNewline(char c) {
    return isspace(c) || c == '\n';
}

void indexBuffer(const char buffer[], struct Word words[], int *wordCount) {
    int i = 0;
    int index = 0;
    while (buffer[i] != '\0') {
        if (!isSpaceOrNewline(buffer[i])) {
            words[index].begin = i;
            words[index].length = 1;
            words[index].count = 1;
            (*wordCount)++;
            i++;

            while (!isSpaceOrNewline(buffer[i]) && buffer[i] != '\0') {
                words[index].length++;
                i++;
            }
            index++;
        } else {
            i++;
        }
    }
}

void emitReport(const char buffer[], const struct Word words[], int wordCount) {
    printf("BEGIN\tLENGTH\tCOUNT\tWORD\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%d\t%d\t%d\t", words[i].begin, words[i].length, words[i].count);
        for (int j = words[i].begin; j < words[i].begin + words[i].length; j++) {
            putchar(buffer[j]);
        }
        printf("\n");
    }
}

int main(void) {
    char buffer[MAX_BUFFER_SIZE];
    struct Word words[MAX_WORDS];
    int wordCount = 0;

    populateBuffer(buffer);
    indexBuffer(buffer, words, &wordCount);
    emitReport(buffer, words, wordCount);

    return 0;
}

*/