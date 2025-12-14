*This project has been created as part of the 42 curriculum by ihasbi.*

# get_next_line

## Description
A C function that reads a file descriptor line by line, returning one line per call. This 42 curriculum project practices file I/O, dynamic memory management, and algorithmic thinking in C.

## Instructions

**Compilation:**
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c -o gnl
```

**Usage:**
```c
#include "get_next_line.h"

int fd = open("file.txt", O_RDONLY);
char *line;
while ((line = get_next_line(fd))) {
    // process line
    free(line);
}
close(fd);
```

## Algorithm Explanation
The algorithm uses a static buffer (stash) to preserve leftover data between calls:
1. Reads from file descriptor into buffer until newline or EOF
2. Joins new data to stash
3. Extracts next line (up to and including newline)
4. Updates stash by removing returned line

This approach efficiently handles lines of any length, minimizes system calls, and ensures proper memory management. The bonus version supports multiple file descriptors using an array of stashes.

## Features
- Handles arbitrary line lengths
- Supports multiple file descriptors (bonus)
- Robust error and memory management

## Resources
- [man 3 read](https://man7.org/linux/man-pages/man2/read.2.html)
- [man 3 malloc](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [Dynamic Memory Allocation in C](https://www.geeksforgeeks.org/dynamic-memory-allocation-in-c-using-malloc-calloc-free-and-realloc/)

**AI Usage:**  
AI helped draft this README and summarize the algorithm for clarity. No code was AI-generated.