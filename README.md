*This project has been created as part of the 42 curriculum by chel-bou.*

# Description

**Get Next Line** is a project that involves writing a function that reads a file or input one line at a time.

The goal is to understand file descriptors, the `read()` system call, static variables, and memory management in C.

The function returns one line at each call, including the newline character when present. It can also handle multiple file descriptors.

# Instructions

### Compilation

Compile the function with your desired `BUFFER_SIZE`:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

To use the function, include `get_next_line.h` in your source file.

### Usage

```c
int     fd;
char    *line;

fd = open("file.txt", O_RDONLY);
line = get_next_line(fd);

while (line)
{
    printf("%s", line);
    free(line);
    line = get_next_line(fd);
}
close(fd);
```

# Algorithm

The function uses a **stash** to store data between calls.

1. **Read:** Read chunks of data from the file descriptor using `read()`.
2. **Store:** Append the newly read data to the stash.
3. **Search:** Continue reading until a newline is found or EOF is reached.
4. **Extract:** Return the first line from the stash.
5. **Update:** Keep the remaining data in the stash for the next call.

This approach avoids losing data between calls and allows the function to return one line at a time.

# Resources

- [read() — Linux manual](https://man7.org/linux/man-pages/man2/read.2.html)
- [open() — Linux manual](https://man7.org/linux/man-pages/man2/open.2.html)
- [close() — Linux manual](https://man7.org/linux/man-pages/man2/close.2.html)
- [Static variables in C](https://en.cppreference.com/w/c/language/static.html)

**AI usage:** AI tools were used to clarify concepts related to file descriptors, static variables, memory management, and the `read()` system call, as well as to help understand parts of the project.