#include <stdio.h>
#include <stdlib.h>
#include "bst.h"

BSTNode *insertBST(BSTNode *root, Book *book) {
    if (root == NULL) {
        BSTNode *node = (BSTNode *)malloc(sizeof(BSTNode));
        if (node == NULL) return NULL;
        node->bookId = book->id;
        node->book = book;
        node->left = node->right = NULL;
        return node;
    }
    if (book->id < root->bookId) root->left = insertBST(root->left, book);
    else if (book->id > root->bookId) root->right = insertBST(root->right, book);
    return root;
}

BSTNode *searchBST(BSTNode *root, int id) {
    while (root != NULL && root->bookId != id) {
        root = (id < root->bookId) ? root->left : root->right;
    }
    return root;
}

static BSTNode *minimumNode(BSTNode *root) {
    while (root != NULL && root->left != NULL) root = root->left;
    return root;
}

BSTNode *deleteBST(BSTNode *root, int id) {
    if (root == NULL) return NULL;
    if (id < root->bookId) root->left = deleteBST(root->left, id);
    else if (id > root->bookId) root->right = deleteBST(root->right, id);
    else {
        if (root->left == NULL) {
            BSTNode *right = root->right;
            free(root);
            return right;
        }
        if (root->right == NULL) {
            BSTNode *left = root->left;
            free(root);
            return left;
        }
        {
            BSTNode *successor = minimumNode(root->right);
            root->bookId = successor->bookId;
            root->book = successor->book;
            root->right = deleteBST(root->right, successor->bookId);
        }
    }
    return root;
}

void displayBSTInorder(const BSTNode *root) {
    if (root == NULL) return;
    displayBSTInorder(root->left);
    if (root->book != NULL)
        printf("%-8d %-30.30s %-24.24s %-12s\n", root->book->id,
               root->book->title, root->book->author,
               root->book->isIssued ? "Issued" : "Available");
    displayBSTInorder(root->right);
}

void freeBST(BSTNode *root) {
    if (root == NULL) return;
    freeBST(root->left);
    freeBST(root->right);
    free(root);
}
