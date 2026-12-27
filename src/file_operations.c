#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file_operations.h"
#include "linked_list.h"

int saveBooks(const Book *head, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) return 0;
    while (head != NULL) {
        /* Text fields are stored on separate lines to preserve spaces. */
        fprintf(file, "%d\n%s\n%s\n%d\n%s\n%d\n",
                head->id, head->title, head->author, head->isIssued,
                head->isIssued ? head->borrower : "",
                head->isIssued ? head->rollNumber : 0);
        head = head->next;
    }
    if (fclose(file) != 0) return 0;
    return 1;
}

Book *loadBooks(const char *filename) {
    FILE *file = fopen(filename, "r");
    Book *head = NULL;
    int id, issued, roll;
    char title[ TITLE_LEN ], author[ AUTHOR_LEN ], borrower[ BORROWER_LEN ];

    if (file == NULL) return NULL;
    while (fscanf(file, "%d\n", &id) == 1) {
        if (fgets(title, sizeof(title), file) == NULL) break;
        if (fgets(author, sizeof(author), file) == NULL) break;
        if (fscanf(file, "%d\n", &issued) != 1) break;
        if (fgets(borrower, sizeof(borrower), file) == NULL) break;
        if (fscanf(file, "%d\n", &roll) != 1) break;

        title[strcspn(title, "\r\n")] = '\0';
        author[strcspn(author, "\r\n")] = '\0';
        borrower[strcspn(borrower, "\r\n")] = '\0';

        if (issued != 0 && issued != 1) continue;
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
