#ifndef BOOK_H
#define BOOK_H

#define TITLE_LEN 100
#define AUTHOR_LEN 80
#define BORROWER_LEN 80
#define DATA_FILE "books.txt"

typedef struct Book {
    int id;
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];
    int isIssued;
    char borrower[BORROWER_LEN];
    int rollNumber;
    struct Book *next;
} Book;

typedef struct BSTNode {
    int bookId;
    Book *book;
    struct BSTNode *left;
    struct BSTNode *right;
} BSTNode;

#endif
