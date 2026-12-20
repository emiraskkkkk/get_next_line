*This project has been created as part of the 42 curriculum by masik.*

# Get Next Line

## Description

The goal of this project is to implement a function that reads a line from a file descriptor and returns it on each call.

The function supports reading from both files and standard input. Each returned line includes the newline character (`\n`) if one is present. When the end of the file is reached and there is nothing left to read, or an error occurs, the function returns `NULL`.

This project introduces static variables, dynamic memory allocation, file descriptors and buffered reading in C.

## Instructions

### Compilation

Compile the source files using the following command:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 -c get_next_line.c get_next_line_utils.c
```

The project can also be compiled without specifying `BUFFER_SIZE`:

```bash
cc -Wall -Wextra -Werror -c get_next_line.c get_next_line_utils.c
```

The default `BUFFER_SIZE` is 1024.

### Usage

Include `get_next_line.h` in your program and call the following function:

```c
char *get_next_line(int fd);
```

Each call returns the next line from the given file descriptor. The returned line must be freed by the caller after use.

To test the function with your own `main.c` file, use the following commands:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o gnl
./gnl
```

## Algorithm

A static buffer stores the most recent block read from the file descriptor. Two static counters track the number of bytes read and the next unread position. The buffer is refilled only when all its bytes have been consumed. This preserves any data after a newline without moving or copying it.

The function builds the returned line in a separate allocation, starting at 64 bytes. When there is no room for another byte and the terminating null character, gnl_grow allocates twice the capacity, copies the existing characters and frees the old allocation. The line includes the newline when present. At EOF, the function returns any unfinished line, or NULL if no bytes remain. A read error discards the partial line.

### Algorithm Justification

Tracking the current position avoids rescanning earlier characters. Doubling the capacity keeps the total number of copied bytes proportional to the line length, even with BUFFER_SIZE set to 1. For a line of n bytes the work is O(n) with O(n + BUFFER_SIZE) storage. The static buffer is shared across calls, so the mandatory version reads one stream at a time.

## Resources

- [read(2) — Linux Manual](https://man7.org/linux/man-pages/man2/read.2.html)
- [malloc(3) — Linux Manual](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [Storage duration and linkage in C](https://en.cppreference.com/w/c/language/storage_duration.html)
- 42 Get Next Line subject.

### AI Usage

AI was used to clarify concepts related to static variables and memory management, review the implementation, suggest test cases and assist with writing this documentation.