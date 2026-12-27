CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -Iinclude
SOURCES = src/main.c src/linked_list.c src/bst.c src/file_operations.c
TARGET = library.exe

all:
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET:.exe=)

.PHONY: all clean
