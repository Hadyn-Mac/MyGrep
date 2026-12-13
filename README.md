# MyGrep

MyGrep is a small C project I'm building to get started with systems
programming. It recreates a few useful parts of `grep` while giving me a place
to practice command-line arguments, strings, file I/O, memory management, and
directory traversal.

This is a learning project, not a complete replacement for GNU `grep`. It
searches for literal text (not regular expressions) and intentionally keeps
the feature set small.

## Features

- Search one file or multiple files.
- Print matching line numbers with `-n`.
- Ignore letter case with `-i`.
- Print only the number of matching lines with `-c`.
- Invert matching with `-v`.
- Search directories recursively with `-r`.
- Combine options before the search pattern.

## Build

You need GCC. On Windows, the project has been built with the MSYS2 UCRT64
GCC toolchain. Open PowerShell with that toolchain available on `PATH`, then
run:

```powershell
gcc -Wall -Wextra -Werror -Iinclude src\main.c src\grep.c src\directory.c -o mygrep.exe
```

On a POSIX-style shell, use:

```sh
gcc -Wall -Wextra -Werror -Iinclude src/main.c src/grep.c src/directory.c -o mygrep
```

## Usage

```text
mygrep [options] <pattern> <file-or-directory> [additional operands...]
```

Options must come before the pattern:

| Option | Description |
| --- | --- |
| `-n` | Print line numbers |
| `-i` | Ignore case |
| `-c` | Print the matching-line count for each file |
| `-v` | Print lines that do not match |
| `-r` | Recursively search directory operands |

Windows examples:

```powershell
.\mygrep.exe -n -i hello tests\sample.txt
.\mygrep.exe -r hello tests
.\mygrep.exe -r -c hello tests
.\mygrep.exe -r -v hello tests\sample.txt tests\subdir
```

When using `-r`, an operand can be either a file or a directory. Recursive
results include the searched file's path.

## Project layout

- `src/` contains the command-line program, file search, and directory traversal.
- `include/` contains shared declarations and search options.
- `tests/` contains small sample files for trying searches.
- `agent/` contains the learning checkpoints and project roadmap.

## Learning goals

As the project grows, I'm using it to learn about:

- C pointers, strings, and memory ownership.
- Command-line parsing and program exit codes.
- Reading files and handling errors.
- Traversing directories and working with platform-specific APIs.
- Keeping platform-specific code separate from reusable search logic.
