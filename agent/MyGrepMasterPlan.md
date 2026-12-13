# MyGrep Master Roadmap

## Project Goal

Build a simplified version of GNU grep in C while learning:

- Command line applications
- Pointers
- Strings
- File I/O
- Memory management
- Error handling
- Data structures
- Directory traversal
- Regular expressions
- Performance optimization

---

# Project Rules

## Learning Rules

- Understand every line before using it.
- Do not copy entire solutions from the internet.
- Ask Copilot for reviews before asking for implementations.
- Prefer hints over full solutions.
- Keep commits small and focused.

---

## Build Requirements

Project must always compile with:

```bash
gcc -Wall -Wextra -Werror
```

---

## Quality Requirements

By project completion:

- [ ] No compiler warnings
- [ ] No memory leaks
- [ ] Clean project structure
- [ ] README documentation
- [ ] Meaningful commit history

---

# Phase 1 - Basic Search ✅

Implements basic pattern matching and file searching.

# Phase 2 - Optional Line Numbers ✅

Adds the `-n` flag and prints the original source line number for matching lines.

# Phase 3 - Case-Insensitive Search ✅

Adds the `-i` flag and supports combining `-i` with `-n` in either order.

# Phase 4 - Match Counting ✅

Adds the `-c` flag to print only the number of matching lines.

# Phase 5 - Invert Match ✅

Adds the `-v` flag to print only lines that do not match the pattern.

# Phase 6 - Multiple Files ✅

Adds support for searching patterns across two or more files and identifying matches by filename.

# Phase 7 - Recursive Directory Search

Adds the `-r` flag to search files inside a directory and its subdirectories.

