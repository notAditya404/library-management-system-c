/*
 * Bridge between the web page and the data structures.
 * The linked list, BST and file code are the same files the console program uses.
 * The issue/return/delete rules mirror those in src/main.c.
 */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include "book.h"
#include "linked_list.h"
#include "bst.h"
#include "file_operations.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#define API EMSCRIPTEN_KEEPALIVE
#else
#define API
#endif

/* Result codes, also used by index.html */
enum { OK = 0, INVALID = 1, DUPLICATE = 2, NOT_FOUND = 3, ALREADY_ISSUED = 4,
       NOT_ISSUED = 5, IS_ISSUED = 6, NO_MEMORY = 7 };

static Book *books = NULL;
static BSTNode *root = NULL;

API int lib_init(void) {
    Book *current;
    freeBST(root);
    freeBooks(books);
    root = NULL;
    books = loadBooks(DATA_FILE);
    for (current = books; current != NULL; current = current->next)
        root = insertBST(root, current);
    return OK;
}

API int lib_save(void) {
    return saveBooks(books, DATA_FILE);
}

API int lib_add(int id, const char *title, const char *author) {
    int result;
    if (id <= 0 || title[0] == '\0' || author[0] == '\0') return INVALID;
    if (searchBST(root, id) != NULL) return DUPLICATE;
    result = addBook(&books, id, title, author);
    if (result != 1) return result == 0 ? DUPLICATE : NO_MEMORY;
    root = insertBST(root, findBook(books, id));
    return OK;
}

API int lib_delete(int id) {
    int result;
    if (searchBST(root, id) == NULL) return NOT_FOUND;
    result = deleteBook(&books, id);
    if (result == -1) return IS_ISSUED;
    if (result != 1) return NOT_FOUND;
    root = deleteBST(root, id);
    return OK;
}

API int lib_issue(int id, const char *student, int roll) {
    BSTNode *node;
    if (student[0] == '\0' || roll <= 0) return INVALID;
    node = searchBST(root, id);
    if (node == NULL) return NOT_FOUND;
    if (node->book->isIssued) return ALREADY_ISSUED;
    node->book->isIssued = 1;
    snprintf(node->book->borrower, sizeof(node->book->borrower), "%s", student);
    node->book->rollNumber = roll;
    return OK;
}

API int lib_return(int id) {
    BSTNode *node = searchBST(root, id);
    if (node == NULL) return NOT_FOUND;
    if (!node->book->isIssued) return NOT_ISSUED;
    node->book->isIssued = 0;
    node->book->borrower[0] = '\0';
    node->book->rollNumber = 0;
    return OK;
}

/* ---- JSON output ---- */
static char *out = NULL;
static size_t used = 0, capacity = 0;

static void append(const char *format, ...) {
    va_list args;
    int needed;
    va_start(args, format);
    needed = vsnprintf(NULL, 0, format, args);
    va_end(args);
    if (needed < 0) return;
    if (used + (size_t)needed + 1 > capacity) {
        size_t bigger = (used + (size_t)needed + 1) * 2;
        char *grown = (char *)realloc(out, bigger);
        if (grown == NULL) return;
        out = grown;
        capacity = bigger;
    }
    va_start(args, format);
    vsnprintf(out + used, capacity - used, format, args);
    va_end(args);
    used += (size_t)needed;
}

static void appendString(const char *text) {
    append("\"");
    for (; *text != '\0'; text++) {
        unsigned char c = (unsigned char)*text;
        if (c == '"' || c == '\\') append("\\%c", c);
        else if (c < 32) append("\\u%04x", c);
        else append("%c", c);
    }
    append("\"");
}

static void appendBook(const Book *b) {
    if (out[used - 1] != '[') append(",");
    append("{\"id\":%d,\"title\":", b->id);
    appendString(b->title);
    append(",\"author\":");
    appendString(b->author);
    append(",\"issued\":%d,\"student\":", b->isIssued);
    appendString(b->borrower);
    append(",\"roll\":%d}", b->rollNumber);
}

static void inorder(const BSTNode *node) {
    if (node == NULL) return;
    inorder(node->left);
    appendBook(node->book);
    inorder(node->right);
}

/* mode 0: all books (list order), 1: sorted by ID (BST), 2: issued only */
API const char *lib_list(int mode) {
    const Book *current;
    used = 0;
    append("[");
    if (mode == 1) inorder(root);
    else
        for (current = books; current != NULL; current = current->next)
            if (mode != 2 || current->isIssued) appendBook(current);
    append("]");
    return out;
}

/* BST search: returns a list with one book, or an empty list */
API const char *lib_search(int id) {
    BSTNode *node = searchBST(root, id);
    used = 0;
    append("[");
    if (node != NULL) appendBook(node->book);
    append("]");
    return out;
}
