# Project Status

## Implemented in source
- Singly linked list for dynamically stored book records
- Binary search tree index by Book ID
- Add, display, search, delete, issue, and return operations
- Issued-book listing with student details
- Inorder BST display for ascending Book IDs
- Text-file save/load

## Before submission
- Compile and test with GCC on the target Windows machine.
- Verify persistence after closing and reopening the program.
- Capture screenshots of the real running program.
- Prepare the final four-page report and presentation using the tested implementation.
- Build and include the Windows executable.

## Build command
`gcc -std=c11 -Wall -Wextra -pedantic -Iinclude src/main.c src/linked_list.c src/bst.c src/file_operations.c -o library.exe`
