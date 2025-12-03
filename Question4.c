#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    int popularity;
} Book;

int findBook(Book shelf[], int n, int id) {
    int i;
    for (i = 0; i < n; i++) {
        if (shelf[i].id == id)
            return i;
    }
    return -1;
}

void addBook(Book shelf[], int *currentSize, int capacity, int id, int popularity, int accessOrder[]) {
    int index = findBook(shelf, *currentSize, id);
    int i;

    if (index != -1) {
        shelf[index].popularity = popularity;
        accessOrder[index] = 0;
    } else {
        if (*currentSize < capacity) {
            shelf[*currentSize].id = id;
            shelf[*currentSize].popularity = popularity;
            accessOrder[*currentSize] = 0;
            (*currentSize)++;
        } else {
            int lruIndex = 0;
            for (i = 1; i < *currentSize; i++) {
                if (accessOrder[i] > accessOrder[lruIndex])
                    lruIndex = i;
            }
            shelf[lruIndex].id = id;
            shelf[lruIndex].popularity = popularity;
            accessOrder[lruIndex] = 0;
        }
    }

    for (i = 0; i < *currentSize; i++) {
        if (shelf[i].id != id)
            accessOrder[i]++;
    }
}

int accessBook(Book shelf[], int currentSize, int id, int accessOrder[]) {
    int index = findBook(shelf, currentSize, id);
    int i;
    if (index != -1) {
        accessOrder[index] = 0;
        for (i = 0; i < currentSize; i++) {
            if (i != index)
                accessOrder[i]++;
        }
        return shelf[index].popularity;
    }
    return -1;
}

int main() {
    int capacity, Q;
    printf("Enter shelf capacity and number of operations: ");
    scanf("%d %d", &capacity, &Q);

    Book shelf[capacity];
    int accessOrder[capacity];
    int currentSize = 0;
    int i;

    for (i = 0; i < capacity; i++) {
        shelf[i].id = -1;
        accessOrder[i] = 0;
    }

    for (i = 0; i < Q; i++) {
        char operation[10];
        printf("\nEnter operation (ADD x y / ACCESS x): ");
        scanf("%s", operation);

        if (strcmp(operation, "ADD") == 0) {
            int id, popularity;
            scanf("%d %d", &id, &popularity);
            addBook(shelf, &currentSize, capacity, id, popularity, accessOrder);
        } else if (strcmp(operation, "ACCESS") == 0) {
            int id;
            scanf("%d", &id);
            int pop = accessBook(shelf, currentSize, id, accessOrder);
            printf("%d\n", pop);
        } else {
            printf("Invalid operation!\n");
        }
    }

    return 0;
}

