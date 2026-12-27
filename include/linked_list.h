#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "book.h"

Book *findBook(Book *head, int id);
int addBook(Book **head, int id, const char *title, const char *author);
int deleteBook(Book **head, int id);
void displayBooks(const Book *head);
void displayIssuedBooks(const Book *head);
void freeBooks(Book *head);

#endif
