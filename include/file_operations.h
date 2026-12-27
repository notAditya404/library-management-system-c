#ifndef FILE_OPERATIONS_H
#define FILE_OPERATIONS_H

#include "book.h"

int saveBooks(const Book *head, const char *filename);
Book *loadBooks(const char *filename);

#endif
