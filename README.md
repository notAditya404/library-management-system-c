# Library Management System in C

A console-based Library Management System developed in standard C for an MCA Data Structures project.

## Data Structures
- **Singly Linked List:** stores book records dynamically.
- **Binary Search Tree (BST):** indexes Book IDs for searching and displays books in ascending Book ID order through inorder traversal.

The BST is not self-balancing, so search is typically O(log n) when reasonably balanced and can degrade to O(n) in the worst case.

## Planned Features
1. Add a book
2. Display all books
3. Search by Book ID
4. Delete a book
5. Issue a book to a student
6. Return a book
7. Display issued books with borrower details
8. Display books sorted by Book ID
9. Save and load records using file handling
10. Exit

## Validation
- Prevent duplicate Book IDs.
- Reject invalid input.
- Prevent issuing an already-issued book.
- Prevent deleting an issued book.

## Project Structure
```
library-management-system-c/
├── src/
├── include/
├── docs/
├── README.md
└── Makefile
```

## Build
The project will use standard C and GCC. Build instructions will be added with the implementation.

## Academic Deliverables
- C source code and executable
- Four-page project report
- Project presentation (PPT)
