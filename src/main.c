#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "book.h"
#include "linked_list.h"
#include "bst.h"
#include "file_operations.h"

static int readInt(const char *prompt, int *value) {
    char line[128], extra;
    long number;
    char *end;
    printf("%s", prompt);
    if (fgets(line, sizeof(line), stdin) == NULL) return 0;
    number = strtol(line, &end, 10);
    if (end == line) return 0;
    while (*end == ' ' || *end == '\t') end++;
    if (*end != '\n' && *end != '\0') return 0;
    if (number < INT_MIN || number > INT_MAX) return 0;
    *value = (int)number;
    (void)extra;
    return 1;
}

static int readText(const char *prompt, char *buffer, size_t size) {
    size_t len;
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) return 0;
    len = strcspn(buffer, "\r\n");
    if (buffer[len] == '\0' && len == size - 1) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
    }
    buffer[len] = '\0';
    return len > 0;
}

static void rebuildBST(BSTNode **root, Book *head) {
    freeBST(*root);
    *root = NULL;
    while (head != NULL) {
        *root = insertBST(*root, head);
        head = head->next;
    }
}

static void addBookMenu(Book **head, BSTNode **root) {
    int id, result;
    char title[TITLE_LEN], author[AUTHOR_LEN];
    if (!readInt("Enter Book ID: ", &id) || id <= 0) {
        printf("Invalid Book ID. Use a positive integer.\n"); return;
    }
    if (searchBST(*root, id) != NULL) {
        printf("A book with this ID already exists.\n"); return;
    }
    if (!readText("Enter title: ", title, sizeof(title)) ||
        !readText("Enter author: ", author, sizeof(author))) {
        printf("Title and author cannot be empty.\n"); return;
    }
    result = addBook(head, id, title, author);
    if (result == 1) {
        Book *book = findBook(*head, id);
        *root = insertBST(*root, book);
        printf("Book added successfully.\n");
    } else printf(result == 0 ? "Duplicate Book ID.\n" : "Memory allocation failed.\n");
}

static void searchBookMenu(BSTNode *root) {
    int id;
    BSTNode *found;
    if (!readInt("Enter Book ID to search: ", &id)) {
        printf("Invalid input.\n"); return;
    }
    found = searchBST(root, id);
    if (found == NULL) printf("Book not found.\n");
    else {
        Book *b = found->book;
        printf("\nBook ID : %d\nTitle   : %s\nAuthor  : %s\nStatus  : %s\n",
               b->id, b->title, b->author, b->isIssued ? "Issued" : "Available");
        if (b->isIssued)
            printf("Student : %s\nRoll No.: %d\n", b->borrower, b->rollNumber);
    }
}

static void deleteBookMenu(Book **head, BSTNode **root) {
    int id, result;
    if (!readInt("Enter Book ID to delete: ", &id)) {
        printf("Invalid input.\n"); return;
    }
    if (searchBST(*root, id) == NULL) {
        printf("Book not found.\n"); return;
    }
    result = deleteBook(head, id);
    if (result == -1) {
        printf("Cannot delete an issued book. Return it first.\n"); return;
    }
    if (result == 1) {
        *root = deleteBST(*root, id);
        printf("Book deleted successfully.\n");
    } else printf("Book not found.\n");
}

static void issueBookMenu(BSTNode *root) {
    int id, roll;
    char student[BORROWER_LEN];
    BSTNode *node;
    if (!readInt("Enter Book ID to issue: ", &id) ||
        !readText("Enter student name: ", student, sizeof(student)) ||
        !readInt("Enter student roll number: ", &roll) || roll <= 0) {
        printf("Invalid input.\n"); return;
    }
    node = searchBST(root, id);
    if (node == NULL) { printf("Book not found.\n"); return; }
    if (node->book->isIssued) { printf("This book is already issued.\n"); return; }
    node->book->isIssued = 1;
    snprintf(node->book->borrower, sizeof(node->book->borrower), "%s", student);
    node->book->rollNumber = roll;
    printf("Book issued successfully.\n");
}

static void returnBookMenu(BSTNode *root) {
    int id;
    BSTNode *node;
    if (!readInt("Enter Book ID to return: ", &id)) {
        printf("Invalid input.\n"); return;
    }
    node = searchBST(root, id);
    if (node == NULL) { printf("Book not found.\n"); return; }
    if (!node->book->isIssued) { printf("This book is not currently issued.\n"); return; }
    node->book->isIssued = 0;
    node->book->borrower[0] = '\0';
    node->book->rollNumber = 0;
    printf("Book returned successfully.\n");
}

int main(void) {
    Book *books = loadBooks(DATA_FILE);
    BSTNode *index = NULL;
    int choice, running = 1;
    rebuildBST(&index, books);

    while (running) {
        printf("\n========== LIBRARY MANAGEMENT SYSTEM ==========\n");
        printf("1. Add new book\n2. Display all books\n3. Search book by ID\n");
        printf("4. Delete book\n5. Issue book\n6. Return book\n");
        printf("7. Display issued books\n8. Display books sorted by ID\n");
        printf("9. Save records\n10. Exit\n");
        if (!readInt("Enter your choice: ", &choice)) {
            printf("Please enter a valid menu number.\n"); continue;
        }
        switch (choice) {
            case 1: addBookMenu(&books, &index); break;
            case 2: displayBooks(books); break;
            case 3: searchBookMenu(index); break;
            case 4: deleteBookMenu(&books, &index); break;
            case 5: issueBookMenu(index); break;
            case 6: returnBookMenu(index); break;
            case 7: displayIssuedBooks(books); break;
            case 8:
                printf("\n%-8s %-30s %-24s %-12s\n", "Book ID", "Title", "Author", "Status");
                printf("--------------------------------------------------------------------------\n");
                displayBSTInorder(index);
                break;
            case 9:
                printf(saveBooks(books, DATA_FILE) ? "Records saved.\n" : "Could not save records.\n");
                break;
            case 10:
                if (!saveBooks(books, DATA_FILE)) printf("Warning: records could not be saved.\n");
                running = 0;
                break;
            default: printf("Choose a number from 1 to 10.\n");
        }
    }
    freeBST(index);
    freeBooks(books);
    printf("Thank you for using the Library Management System.\n");
    return 0;
}
