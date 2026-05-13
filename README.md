*This project was developed as part of the 42 curriculum by sitrakaa.*

---

## Description

`get_next_line` is a C function that reads from a file descriptor (`fd`) and returns exactly one line per call, while keeping the reading state between calls using a `static` variable.

A "line" is defined as a sequence of characters terminated by `\n`, or by EOF if the file does not end with a newline. The returned string includes the `\n` when present. The caller is responsible for freeing the returned string.

The function works with any valid file descriptor: a regular file, standard input (`0`), or any other readable fd. It must behave correctly regardless of the `BUFFER_SIZE` value passed at compile time — from `1` (one byte per read) up to very large values.

The core challenge of the project is that `read` does not respect line boundaries. A single `read` call may return half a line, one full line, or several lines at once. The function must therefore accumulate raw data across multiple `read` calls and extract exactly one line at a time, without losing or re-reading any bytes.

This is solved by keeping a persistent `stash` string in a `static` variable. Between calls, `stash` holds any data that was already read from the fd but not yet returned — typically the beginning of the next line. On each call, new data is appended to `stash` only until a `\n` is found (or EOF is reached), then one line is extracted and the remainder is kept for next time.

Project goals:

* understand and use static variables across function calls;
* handle low-level input with `read` and correctly manage partial reads;
* manage dynamic memory safely with no leaks across the full read loop;
* keep correct behavior for any `BUFFER_SIZE`, including edge cases like `1`.

The function must return:

* a string containing the line (including `\n` when present),
* `NULL` when there is nothing left to read or when an error occurs.

---

## Instructions

### Mandatory files

* `get_next_line.c`
* `get_next_line_utils.c`
* `get_next_line.h`

### Bonus files

* `get_next_line_bonus.c`
* `get_next_line_utils_bonus.c`
* `get_next_line_bonus.h`

### Compilation (mandatory)

Example with `BUFFER_SIZE=42`:

```
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

Compilation without explicitly defining `BUFFER_SIZE` (default value set in the header):

```
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c
```

### Compilation (bonus)

```
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c
```

### Quick `main.c` test example

Use this minimal `main.c` to test line-by-line reading:

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int	main(int argc, char **argv)
{
	int		fd;
	char	*line;

	if (argc != 2)
	{
		printf("Usage: %s <file>\n", argv[0]);
		return (1);
	}
	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
	{
		perror("open");
		return (1);
	}
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

Compile and run:

```
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c && ./a.out test1
```

---

## Testing

Recommended test cases:

* empty files;
* files with and without final `\n`;
* very long lines;
* very small (`1`) and very large `BUFFER_SIZE`;
* multiple file descriptors (bonus).

---

## Selected algorithm and justification

### Core idea

The implementation uses a persistent string (`stash`) that survives across calls via `static`:

1. Read chunks of `BUFFER_SIZE` bytes with `read`.
2. Append each chunk to `stash` using `ft_append_block`.
3. Stop reading as soon as `\n` is found in `stash` (checked by `ft_has_sep`) or on EOF.
4. Extract one output line from `stash` with `ft_extract_line`.
5. Keep the remaining part of `stash` for the next call via `ft_update_stash`.

### Why this approach

* It follows the subject requirement: incremental reading instead of loading the full file.
* It is efficient: already-read data is reused and not read again.
* It is robust for common edge cases (EOF, file without trailing newline, long lines).
* It directly demonstrates the intended use of `static` state.

### Mandatory flow details

* `ft_read_to_stash(stash, fd)`: allocates a `block` of `BUFFER_SIZE + 1` bytes, reads into it in a loop, and appends each chunk to `stash` until `SEP` is found or reading ends.
* `ft_has_sep(stash)`: scans `stash` for the `SEP` character (`\n`) to stop reading early once a full line is available.
* `ft_append_block(stash, block, bytes)`: null-terminates the raw `block` and concatenates it onto `stash` via `ft_strjoin`, freeing the old pointer.
* `ft_extract_line(stash)`: allocates and returns a new string containing everything up to and including `SEP`.
* `ft_update_stash(stash)`: copies everything after `SEP` into a new string, frees the old `stash`, and returns the leftover (or `NULL` if nothing remains).

### Bonus: multiple FDs with one static array

To support multiple file descriptors simultaneously, the bonus version changes the single `static char *stash` into a static array of 1024 pointers:

```c
static char *stash[1024];
```

Each `fd` indexes directly into this array, giving it its own independent stash. Calls can alternate freely (`fd 3`, then `fd 4`, then `fd 3`, etc.) without mixing state. The function also validates the fd range:

```c
if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
    return (NULL);
```

### Complexity (high-level)

* Time: proportional to the total number of bytes read.
* Memory: proportional to the current line size plus unconsumed remainder.

---

## Resources

### Technical references

* `read(2)` manual: <https://man7.org/linux/man-pages/man2/read.2.html>
* `malloc(3)` / `free(3)` manual: <https://man7.org/linux/man-pages/man3/malloc.3.html>
* `open(2)` manual: <https://man7.org/linux/man-pages/man2/open.2.html>
* C reference (strings, memory): <https://en.cppreference.com/w/c>

---

## AI usage

Claude was used only as a learning support tool to:

* verify the README structure and content against the source code and the subject.

No code was produced or altered using AI tools — the entire implementation was written by the author.
