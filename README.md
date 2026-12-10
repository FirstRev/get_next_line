*This project has been created as part of the 42 curriculum by \<akadirog>.*

# get_next_line

## Description

**get_next_line** is a C function that returns **one line at a time** from a file descriptor. Calling it repeatedly in a loop reads a whole file (or the standard input) line by line, without loading the entire file in memory.

```c
char *get_next_line(int fd);
```

| Situation | Return value |
|---|---|
| A line was read | the line, **including** the seperator `\n` |
| Last line of a file that reaches EOF | the line, without seperator `\n` |
| Nothing left to read | `NULL` |
| Error (`fd < 0`, `read` failure, `malloc` failure) | `NULL` |

### Allowed and forbidden items

| Allowed |
|---|
| `read`, `malloc`, `free` | 
| `static` variables |

| Forbidden |
|---|
| `lseek()`  is forbidden|

## Instructions

### Files

| File | Content |
|---|---|
| `get_next_line.c` | `get_next_line` '`fill_from_buf` `fill_buf_remains` `validate_line` `update_nx_idx` |
| `get_next_line_utils.c` | `ft_strlen`, `ft_strchr`, `ft_memmove`, `init_buffer` |
| `get_next_line.h` | prototypes, the `t_buffer` structure, `SEP`, default `BUFFER_SIZE` |

### Compilation

The function has no `main`, so it is compiled together with your own test file. `BUFFER_SIZE` can be chosen at compile time. Complile command from linux terminal is;

```
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

If `-D BUFFER_SIZE` is not given, the default value from `get_next_line.h` is determined, so this also compiles:

```
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c
```

### Usage

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int	main(int argc, char *argv[])
{
	int		fd;
	char	*line;

	fd = open(argv[1], O_RDONLY);
	(void)argc;
	while ((line = get_next_line(fd)))
	{
		printf("%s", line);
		free(line);
	}
    // for line by line testings;
	// int i = 0;
	// while (i < 1)
	// {
	// 	line = get_next_line(fd);
	// 	printf("%s", line);
	// 	free(line);
	// 	i++;
	// }
	close(fd);
	return (0);
}
```

- Every returned line is allocated with `malloc`: the **caller must `free` it**.
- To read the standard input, use `fd = 0`.
- Read a file to the end. The buffer is freed when `read` returns `0` or `-1`.

### Testing ideas

Try different values of `BUFFER_SIZE`: `1`, `4`, `42`, `9999`, `10000000`.

| Test | What it checks |
|---|---|
| empty file | returns `NULL` |
| invalid `fd` (`-1`, closed fd) | returns `NULL` |
| file with only seperator `\n`'s | returns seperator `\n`'s, then `NULL` |
| last line without `\n` | line is returned without `\n` |
| line longer than `BUFFER_SIZE` | the line may built from mutliple reads |
| several lines inside one read | the leftover is kept in static buffer to be used on next calls |
| standard input | works with `fd = 0` |
| `valgrind --leak-check=full` | no leaks, no invalid reads |

## Technical choices

### Data structure: one buffer with a index keeper

The leftover text between two calls is stored in a structure:

```c
typedef struct s_buffer
{
    char    memory[BUFFER_SIZE + 1];   // +1 for '\0'
    int     nx_in;                     // -1 if no '\n' preserved
}   t_buffer;
```

- `memory` is the area that `read` writes into. It has one extra byte so a `'\0'` can always be placed after the bytes that were read.
- `nx_in` is the index in `memory` where the **next line starts**, if the buffer still contains text after a `\n`. It is `-1` when there is nothing left to use.

### The static variable

Inside `get_next_line` there is one variable:

```c
static t_buffer *buffer;
```

It is a **pointer**, initialised to `NULL` by C, and it keeps its value between calls. It is not a global variable: only `get_next_line` can reach it. The structure itself is created with `malloc` by `init_buffer()` (all bytes set to `'\0'`, `nx_in = -1`). Because it lives on the heap, even `BUFFER_SIZE = 10000000` does not overflow the stack.

### Memory

- `buffer` is allocated on the first call and freed when `read` returns `0` (end of file) or `-1` (error). The next call starts again with a new one.
- The line is built with `malloc` each time a piece is added. The old piece is freed right after the copy, so only one `line` exists at a time.
- The returned line belongs to the caller.
- If a program stops reading before the end of the file, `buffer` is still referenced by the static pointer. It is "still reachable" and is not freed until a read reaches the end.

### Functions

| Function | Role |
|---|---|
| `get_next_line` | main gnl call: checks arguments, uses the leftover, reads when needed |
| `fill_buf_remains` | builds a new line from the leftover text already in `memory`, starting at `nx_in` |
| `fill_from_buf` | adds to the line the part of the read data that ends at the first `\n` |
| `update_nx_idx` | updates `nx_in` to the start of the next line's index in `memory`, or sets it to `-1` |
| `validate_line` | decides what to return at the end (the line or `NULL`) and frees `buffer` at the end of the file or on error |
| `init_buffer` | allocates and zeroes `memory`'s bytes of a `t_buffer` |
| `ft_strlen`, `ft_strchr`, `ft_memmove` | string helpers (own versions, `libft` library is not allowed) |

`SEP` is defined as `'\n'` in the header and is used everywhere instead of the character itself.

## Algorithm

Each call of `get_next_line(fd)` follows these steps:

1. **Check** that `fd >= 0` and `BUFFER_SIZE > 0`, otherwise return `NULL`.
2. **Get the buffer**: if the static pointer is `NULL`, create it with `init_buffer()`.
3. **Start an empty line** (a 1-byte string containing `'\0'`).
4. **Use the leftover**: if `nx_in != -1`, `fill_buf_remains` copies from `memory[nx_in]` up to and including the next `\n` (or to the end of the stored text) into the line, then `update_nx_idx` moves `nx_in` to the next line, if there is one.
5. **Read more, only if needed**: while the line has no `\n` and the last `read` returned more than `0`, call `read(fd, memory, BUFFER_SIZE)`. After each successful read, `fill_from_buf` appends the bytes up to the first `\n` (included) to the line and `update_nx_idx` marks where the rest begins.
6. **Finish** with `validate_line`:
   - if the last `read` returned `0` or `-1`, `buffer` is freed and set to `NULL`;
   - if it was an error (`-1`) or the line is empty, the line is freed and `NULL` is returned;
   - otherwise the line is returned (this is the last line of a file that does not end with `\n`).

### Example

File content `"ab\ncd\nef"` (no final `\n`), `BUFFER_SIZE = 4`:

| Call | What happens | `memory` | `nx_in` | Returns |
|---|---|---|---|---|
| 1 | no leftover; `read` gives `ab\nc`; line stops at the first `\n` | `ab\nc` | `3` | `"ab\n"` |
| 2 | leftover `c` is copied; no `\n`, so `read` gives `d\nef` | `d\nef` | `2` | `"cd\n"` |
| 3 | leftover `ef` is copied; no `\n`, so `read` returns `0`; buffer freed | freed | - | `"ef"` |
| 4 | new buffer; `read` returns `0`; line is empty; buffer freed | freed | - | `NULL` |

### Why this algorithm

- **It reads as little as possible.** Data is only read when the line has no `\n` yet. When a `read` contains several lines, the rest stays in `memory` and is used by the next calls without calling `read` again.
- **No byte is lost or read twice.** `nx_in` always says where the unused text starts, whatever the value of `BUFFER_SIZE`.
- **The leftover can never be larger than `BUFFER_SIZE`.** Only the last `read` is kept, so the stored text has a fixed maximum size. Only the line itself grows.
- **Edge values of `BUFFER_SIZE` work.** With `1`, each `read` gives one byte and the line grows byte by byte. With a very large value, one `read` takes in many lines, and `nx_in` walks through them over the next calls.

### Limitations

- The buffer is shared by all calls, so the function follows **one file descriptor at a time**.
- A line is copied into a new allocation after every `read`. For a very long line and a small `BUFFER_SIZE` this means many small copies.
- Binary files (containing `'\0'`) are undefined behaviour, as allowed by the subject.

## Resources

- `read(2)` manual page: `man 2 read`
- read() function: https://stackoverflow.com/questions/68144753/using-read-for-reading-a-file-in-c
- Static variables in C: https://en.wikipedia.org/wiki/Static_variable
- File descriptors: https://en.wikipedia.org/wiki/File_descriptor
- Valgrind documentation: https://valgrind.org/docs/manual/quick-start.html

### Use of AI

This project was created with AI assistants (ChatGPT and Claude) as a study aid, following the [42 Intra instructions](https://meta.intra.42.fr/articles/welcome-to-the-era-of-ai-but-you-re-not-alone) for:

- writing and structuring this README.
- Learning about compiler call -D
- Explaining Valgrind outputs.
- Explaining fsanitize calls.
- Guideance tool for debugging related to memory leaks.

All of the source code (`*.c` and `*.h` files) was written by akadirog.
