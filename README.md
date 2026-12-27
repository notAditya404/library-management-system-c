# Library Management System in C

A console-based Library Management System developed in standard C for an MCA Data Structures project.

## Features

1. Add new books with unique positive Book IDs
2. Display all books
3. Search for a book by ID using a Binary Search Tree
4. Delete books (issued books cannot be deleted)
5. Issue a book to a student
6. Return an issued book
7. Display issued books with student name and roll number
8. Display books sorted by ID using inorder BST traversal
9. Save and load records using file handling
10. Exit (records are saved automatically)

## Data Structures

- **Singly Linked List:** owns and stores book records dynamically. Adding at the end and finding a record take O(n) time in this implementation.
- **Binary Search Tree:** indexes Book IDs and stores pointers to the corresponding linked-list records. Search, insertion, and deletion take O(log n) on average when the tree is reasonably balanced, and O(n) in the worst case because the BST is not self-balancing.
- **File handling:** stores each book field on a separate line in `books.txt`; the file is created in the program's working directory.

## Validation

- Duplicate Book IDs are rejected.
- Book IDs and student roll numbers must be positive integers.
- Empty titles, authors, and student names are rejected.
- A book already issued cannot be issued again.
- An issued book cannot be deleted until it is returned.
- Invalid menu input is handled without terminating the program.

## Project Structure

```text
library-management-system-c/
├── src/
│   ├── main.c
│   ├── linked_list.c
│   ├── bst.c
│   └── file_operations.c
├── include/
│   ├── book.h
│   ├── linked_list.h
│   ├── bst.h
│   └── file_operations.h
├── tests/
│   └── integration_test.sh
├── docs/
├── .github/workflows/build.yml
├── Makefile
└── README.md
```

## Build

With GCC installed, run:

```bash
make
```

Or compile directly:

```bash
gcc -std=c11 -Wall -Wextra -pedantic -Iinclude src/main.c src/linked_list.c src/bst.c src/file_operations.c -o library
```

On Windows, a prebuilt executable is published as the `library-management-system-windows` artifact in the successful GitHub Actions workflow run.

## Testing

The GitHub Actions workflow compiles with warnings treated as errors, runs an end-to-end integration test on Linux, and compiles a Windows executable using MinGW.

## Web Version

`web/` contains a browser front end. `web/web_api.c` connects it to the same linked list, BST and file handling source files, compiled to WebAssembly with Emscripten. There is no server: the program runs in the visitor's browser and records are stored in that browser only.

The `Web version` workflow builds and tests it, and publishes it with GitHub Pages from `main` (set **Settings → Pages → Source** to **GitHub Actions** once).

## Academic Deliverables

The source code and build workflow are maintained in this repository. The four-page report and presentation will be added after the final application test and screenshot capture.
