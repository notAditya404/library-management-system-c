#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file_operations.h"
#include "linked_list.h"

static int readLine(FILE *file, char *buffer, size_t size) {
    size_t len;
    if (fgets(buffer, (int)size, file) == NULL) return 0;
    len = strcspn(buffer, "\r\n");
    if (buffer[len] == '\0' && len == size - 1) {
        int ch;
        while ((ch = fgetc(file)) != '\n' && ch != EOF) {}
    }
    buffer[len] = '\0';
    return 1;
}

static int readIntegerLine(FILE *file, int *value) {
    char line[64], *end;
    long number;
    if (!readLine(file, line, sizeof(line))) return 0;
    number = strtol(line, &end, 10);
    if (end == line || *end != '\0' || number < -2147483647L - 1 || number > 2147483647L)
        return 0;
    *value = (int)number;
    return 1;
}

int saveBooks(const Book *head, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) return 0;
    while (head != NULL) {
        /* Each field occupies its own line; blank borrower lines are valid. */
        if (fprintf(file, "%d\n%s\n%s\n%d\n%s\n%d\n",
                    head->id, head->title, head->author, head->isIssued,
                    head->isIssued ? head->borrower : "",
                    head->isIssued ? head->rollNumber : 0) < 0) {
            fclose(file);
            return 0;
        }
        head = head->next;
    }
    if (fclose(file) != 0) return 0;
    return 1;
}

Book *loadBooks(const char *filename) {
    FILE *file = fopen(filename, "r");
    Book *head = NULL;
    int id, issued, roll;
    char title[TITLE_LEN], author[AUTHOR_LEN], borrower[BORROWER_LEN];

    if (file == NULL) return NULL;
    while (readIntegerLine(file, &id)) {
        if (!readLine(file, title, sizeof(title)) ||
            !readLine(file, author, sizeof(author)) ||
            !readIntegerLine(file, &issued) ||
            !readLine(file, borrower, sizeof(borrower)) ||
            !readIntegerLine(file, &roll)) break;

        if (id <= 0 || (issued != 0 && issued != 1) || (issued && roll <= 0))
            continue;
        if (addBook(&head, id, title, author) == 1) {
            Book *book = findBook(head, id);
            book->isIssued = issued;
            if (issued) {
                snprintf(book->borrower, sizeof(book->borrower), "%s", borrower);
                book->rollNumber = roll;
            }
        }
    }
    fclose(file);
    return head;
}
