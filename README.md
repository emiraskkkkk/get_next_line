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

The implementation uses a static character pointer called `stash` to preserve unread data between function calls.

### Reading the Data

A buffer of `BUFFER_SIZE + 1` bytes is allocated dynamically. The function reads data from the file descriptor until a newline character is found or the end of the file is reached.

Each block of data is appended to the stash using `gnl_strjoin`. The previous allocation is freed after joining the strings.

### Extracting the Line

Once a newline character is found or the reading process is complete, `gnl_extract_line` allocates memory for the current line and copies the characters from the stash, including the newline character if present.

### Preserving the Remaining Data

After extracting the line, `gnl_trim_stash` moves the remaining characters to the beginning of the existing stash.

If there are no remaining characters, the stash is freed and set to `NULL`.

The remaining data is available for the next function call.

### Algorithm Justification

A static variable was chosen because a single call to `read()` may return more than one line. Without preserving the remaining data, characters belonging to the next line would be lost between function calls.

Dynamic memory allocation allows the function to handle lines of different lengths independently of the buffer size.

The remaining data is shifted within the existing allocation to avoid an additional memory allocation when updating the stash.

This approach keeps the implementation simple while allowing the function to read files progressively without loading the entire file into memory.

## Resources

- [read(2) — Linux Manual](https://man7.org/linux/man-pages/man2/read.2.html)
- [malloc(3) — Linux Manual](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [Storage duration and linkage in C](https://en.cppreference.com/w/c/language/storage_duration.html)
- 42 Get Next Line subject.

### AI Usage

AI was used to clarify concepts related to static variables and memory management, review the implementation, suggest test cases and assist with writing this documentation.