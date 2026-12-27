#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "linked_list.h"

Book *findBook(Book *head, int id) {
    while (head != NULL) {
        if (head->id == id) return head;
        head = head->next;
    }
    return NULL;
}

int addBook(Book **head, int id, const char *title, const char *author) {
    Book *node, *tail;
    if (findBook(*head, id) != NULL) return 0;

    node = (Book *)malloc(sizeof(Book));
    if (node == NULL) return -1;

    node->id = id;
    snprintf(node->title, sizeof(node->title), "%s", title);
    snprintf(node->author, sizeof(node->author), "%s", author);
    node->isIssued = 0;
    node->borrower[0] = '\0';
    node->rollNumber = 0;
    node->next = NULL;

    if (*head == NULL) {
        *head = node;
    } else {
        tail = *head;
        while (tail->next != NULL) tail = tail->next;
        tail->next = node;
    }
    return 1;
}

int deleteBook(Book **head, int id) {
    Book *current = *head, *previous = NULL;
    while (current != NULL && current->id != id) {
        previous = current;
        current = current->next;
    }
    if (current == NULL) return 0;
    if (current->isIssued) return -1;

    if (previous == NULL) *head = current->next;
    else previous->next = current->next;
    free(current);
    return 1;
}

void displayBooks(const Book *head) {
    if (head == NULL) {
        printf("\nNo books found.\n");
        return;
    }
    printf("\n%-8s %-30s %-24s %-12s\n", "Book ID", "Title", "Author", "Status");
    printf("--------------------------------------------------------------------------\n");
    while (head != NULL) {
        printf("%-8d %-30.30s %-24.24s %-12s\n", head->id, head->title,
               head->author, head->isIssued ? "Issued" : "Available");
        head = head->next;
    }
}

void displayIssuedBooks(const Book *head) {
    int found = 0;
    printf("\n%-8s %-25s %-22s %-12s\n", "Book ID", "Title", "Student", "Roll No.");
    printf("--------------------------------------------------------------------------\n");
    while (head != NULL) {
        if (head->isIssued) {
            printf("%-8d %-25.25s %-22.22s %-12d\n", head->id, head->title,
                   head->borrower, head->rollNumber);
            found = 1;
        }
        head = head->next;
    }
    if (!found) printf("No books are currently issued.\n");
}

void freeBooks(Book *head) {
    while (head != NULL) {
        Book *next = head->next;
        free(head);
        head = next;
    }
}
