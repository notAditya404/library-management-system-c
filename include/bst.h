#ifndef BST_H
#define BST_H

#include "book.h"

BSTNode *insertBST(BSTNode *root, Book *book);
BSTNode *searchBST(BSTNode *root, int id);
BSTNode *deleteBST(BSTNode *root, int id);
void displayBSTInorder(const BSTNode *root);
void freeBST(BSTNode *root);

#endif
