#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 5
#define MAX_LINE_LENGTH 1024

// Function to insert a line at a given index
void insertLine(char ***lines, int *numLines, int *capacity, int index, const char *text) {
    if (index < 0 || index > *numLines) {
        printf("Invalid index to insert!\n");
        return;
    }

    // Expand capacity if needed
    if (*numLines >= *capacity) {
        int newCapacity = (*capacity) * 2;
        char **temp = realloc(*lines, newCapacity * sizeof(char *));
        if (!temp) {
            printf("Error: Failed to realloc memory\n");
            return;
        }
        *lines = temp;
        *capacity = newCapacity;
    }

    // Shift pointers to make room
    memmove(&(*lines)[index + 1], &(*lines)[index], (*numLines - index) * sizeof(char *));

    // Allocate exact memory for the new line
    (*lines)[index] = malloc(strlen(text) + 1);
    if (!(*lines)[index]) {
        printf("Error: Failed to malloc memory for new line\n");
        return;
    }
    strcpy((*lines)[index], text);

    (*numLines)++;
}

// Function to delete a line at a given index
void deleteLine(char **lines, int *numLines, int index) {
    if (index < 0 || index >= *numLines) {
        printf("Invalid index to delete!\n");
        return;
    }

    free(lines[index]); // free memory of the line
    memmove(&lines[index], &lines[index + 1], (*numLines - index - 1) * sizeof(char *));
    (*numLines)--;
}

// Function to print all lines
void printAllLines(char **lines, int numLines) {
    printf("---- Text Editor Content ----\n");
    int i;
    for (i = 0; i < numLines; i++) {
        printf("%d: %s\n", i + 1, lines[i]);
    }
}

// Function to free all allocated memory
void freeAll(char **lines, int numLines) {
    int i;
    for (i = 0; i < numLines; i++) {
        free(lines[i]);
    }
    free(lines);
}

// Shrink the array to fit exactly the number of lines
char **shrinkToFit(char **lines, int numLines) {
    char **temp = realloc(lines, numLines * sizeof(char *));
    if (!temp && numLines > 0) {
        printf("Error: Failed to shrink memory\n");
        return lines; // return old pointer
    }
    return temp;
}

// Save all lines to a file
void saveToFile(char **lines, int numLines, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("Error: Failed to open file for writing\n");
        return;
    }
    int i;
    for (i = 0; i < numLines; i++) {
        fprintf(fp, "%s\n", lines[i]);
    }
    fclose(fp);
    printf("File saved successfully to %s\n", filename);
}

// Load lines from a file
char **loadFromFile(const char *filename, int *numLines, int *capacity) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Error: Failed to open file for reading\n");
        return NULL;
    }

    char **lines = malloc(INITIAL_CAPACITY * sizeof(char *));
    if (!lines) {
        printf("Error: Failed to allocate memory\n");
        fclose(fp);
        return NULL;
    }

    char buffer[MAX_LINE_LENGTH];
    *numLines = 0;
    *capacity = INITIAL_CAPACITY;

    while (fgets(buffer, MAX_LINE_LENGTH, fp)) {
        buffer[strcspn(buffer, "\n")] = '\0'; // remove newline

        if (*numLines >= *capacity) {
            int newCapacity = (*capacity) * 2;
            char **temp = realloc(lines, newCapacity * sizeof(char *));
            if (!temp) {
                printf("Error: Failed to realloc memory\n");
                break;
            }
            lines = temp;
            *capacity = newCapacity;
        }

        lines[*numLines] = malloc(strlen(buffer) + 1);
        if (!lines[*numLines]) {
            printf("Error: Failed to allocate memory for line\n");
            break;
        }
        strcpy(lines[*numLines], buffer);
        (*numLines)++;
    }

    fclose(fp);
    return lines;
}

// Main program
int main() {
    char **lines = malloc(INITIAL_CAPACITY * sizeof(char *));
    if (!lines) {
        printf("Error: Failed to allocate memory\n");
        return 1;
    }

    int numLines = 0;
    int capacity = INITIAL_CAPACITY;
    int choice;
    int i;

    do {
        printf("\n--- Minimal Text Editor ---\n");
        printf("1. Insert Line\n2. Delete Line\n3. Print All Lines\n4. Shrink to Fit\n");
        printf("5. Save to File\n6. Load from File\n7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        if (choice == 1) {
            int index;
            char buffer[MAX_LINE_LENGTH];
            printf("Enter line index to insert (0-based): ");
            scanf("%d", &index);
            getchar();

            printf("Enter text: ");
            fgets(buffer, MAX_LINE_LENGTH, stdin);
            buffer[strcspn(buffer, "\n")] = '\0';

            insertLine(&lines, &numLines, &capacity, index, buffer);

        } else if (choice == 2) {
            int index;
            printf("Enter line index to delete (0-based): ");
            scanf("%d", &index);
            getchar();

            deleteLine(lines, &numLines, index);

        } else if (choice == 3) {
            printAllLines(lines, numLines);

        } else if (choice == 4) {
            lines = shrinkToFit(lines, numLines);
            capacity = numLines;
            printf("Shrink to fit completed.\n");

        } else if (choice == 5) {
            char filename[100];
            printf("Enter filename to save: ");
            scanf("%s", filename);
            getchar();

            saveToFile(lines, numLines, filename);

        } else if (choice == 6) {
            char filename[100];
            printf("Enter filename to load: ");
            scanf("%s", filename);
            getchar();

            freeAll(lines, numLines);
            lines = loadFromFile(filename, &numLines, &capacity);
            if (!lines) {
                printf("Failed to load file. Creating new buffer.\n");
                lines = malloc(INITIAL_CAPACITY * sizeof(char *));
                numLines = 0;
                capacity = INITIAL_CAPACITY;
            } else {
                printf("File loaded successfully.\n");
            }

        } else if (choice == 7) {
            printf("Exiting...\n");

        } else {
            printf("Invalid choice!\n");
        }

    } while (choice != 7);

    freeAll(lines, numLines);
    return 0;
}

