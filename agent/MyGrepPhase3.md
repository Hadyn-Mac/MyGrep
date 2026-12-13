# MyGrep Checkpoint 3 - Case-Insensitive Search

## Goal

Implement support for the `-i` flag.

Current behavior:

```bash
./mygrep hello tests/sample.txt
```

Matches only lines containing lowercase `hello`.

New behavior:

```bash
./mygrep -i hello tests/sample.txt
```

Matches lines containing `hello` regardless of letter case.

Example input:

```text
hello world
HELLO again
HeLLo again
goodbye
```

Example output:

```text
hello world
HELLO again
HeLLo again
```

The `-n` behavior must continue to work:

```bash
./mygrep -n hello tests/sample.txt
```

Combining `-i` and `-n` is also supported:

```bash
./mygrep -i -n hello tests/sample.txt
./mygrep -n -i hello tests/sample.txt
```

Both combined forms must print matching lines with case-insensitive matching and line numbers.

---

# Learning Objectives

This checkpoint focuses on:

- Parsing multiple optional flags
- Boolean configuration passed into functions
- Character and string comparison
- Avoiding case-folding bugs
- Keeping option handling separate from file searching

---

# Copilot Review Instructions

When reviewing this checkpoint:

1. Do not provide the complete implementation.
2. Act as a code reviewer.
3. Verify all success criteria.
4. Explain flag parsing and case-comparison issues.
5. Suggest improvements without rewriting the project.
6. Point out edge cases.
7. Verify the code still compiles cleanly with:

```bash
gcc -Wall -Wextra -Werror
```

---

# Requirements

Support these valid command formats:

## Normal search

```bash
./mygrep <pattern> <file>
```

Uses case-sensitive matching.

---

## Case-insensitive search

```bash
./mygrep -i <pattern> <file>
```

Uses case-insensitive matching.

---

## Line numbers

```bash
./mygrep -n <pattern> <file>
```

Uses case-sensitive matching and line numbers.

---

## Combined flags

```bash
./mygrep -i -n <pattern> <file>
./mygrep -n -i <pattern> <file>
```

Uses case-insensitive matching and line numbers.

Flag order must not change the result.

---

# Suggested Design

Consider extending the search function with a clear case-insensitive option:

```c
int search_file(const char *pattern,
                const char *filename,
                bool print_line_numbers,
                bool case_insensitive);
```

You may create a small helper that compares a line and pattern without modifying the original strings.

You may use character conversion facilities from `<ctype.h>`, but consider carefully how `char` values are passed to conversion functions.

The implementation should make it obvious whether matching is case-sensitive or case-insensitive. It should not add separate search loops for every flag combination.

---

# Success Criteria

## Argument Parsing

- [ ] Detects `-i` when it is provided
- [ ] Detects `-i` when it is not provided
- [ ] Preserves existing `-n` parsing
- [ ] Supports both `-i -n` and `-n -i`
- [ ] Parses pattern and filename correctly
- [ ] Rejects unknown flags
- [ ] Handles invalid argument counts

---

## Search Behavior

- [ ] Prints matching lines
- [ ] Preserves exact case-sensitive behavior for default searches
- [ ] Matches mixed-case text when `-i` is used
- [ ] Does not modify the line or pattern
- [ ] Omits line numbers by default
- [ ] Shows line numbers when `-n` is requested

---

## Error Handling

- [ ] Invalid argument count handled
- [ ] Usage message displayed
- [ ] Unknown flags do not get treated as patterns
- [ ] Program exits gracefully
- [ ] Missing files continue to report `Error: Could not open file`
- [ ] File is closed properly

Example usage text:

```text
Usage:
    ./mygrep <pattern> <file>
    ./mygrep -n <pattern> <file>
    ./mygrep -i <pattern> <file>
    ./mygrep -i -n <pattern> <file>
```

---

## Code Quality

- [ ] No compiler warnings
- [ ] No duplicated search logic
- [ ] No unnecessary global variables
- [ ] `main()` remains focused on argument parsing and dispatch
- [ ] Search behavior remains in `grep.c`
- [ ] Header file contains declarations only

---

# Edge Cases To Test

## Case-Sensitive Match

```bash
./mygrep hello tests/sample.txt
```

Should not match `HELLO` or `HeLLo`.

---

## Case-Insensitive Match

```bash
./mygrep -i hello tests/sample.txt
```

Should match `hello`, `HELLO`, and `HeLLo`.

---

## No Match

```bash
./mygrep -i banana tests/sample.txt
```

Expected:

```text
(no output)
```

---

## Combined Flags

```bash
./mygrep -i -n hello tests/sample.txt
```

Each match should include its original source line number.

```bash
./mygrep -n -i hello tests/sample.txt
```

Should produce the same result.

---

## Missing File

```bash
./mygrep -i hello fake.txt
```

Expected:

```text
Error: Could not open file fake.txt
```

---

## Missing Arguments

```bash
./mygrep -i
```

Expected:

```text
Usage message
```

---

# Definition Of Done

Checkpoint is complete when:

- Basic grep functionality still works
- Optional line numbers still work
- Case-insensitive matching works
- Combined `-i` and `-n` flags work in either order
- Program compiles cleanly
- Copilot review passes all checks
- Changes committed to Git

Recommended commit message:

```bash
git commit -m "Add case-insensitive search"
```
