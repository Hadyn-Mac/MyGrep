# MyGrep Learning Project

## Goal

Build a simplified version of `grep` in C while learning:

- Command line arguments
- File I/O
- Strings
- Pointers
- Memory management
- Error handling
- Project organization

## Copilot Review Instructions

When reviewing this project:

1. Do NOT generate the full solution unless explicitly asked.
2. Act as a senior engineer performing a code review.
3. Verify checkpoints are met.
4. Point out bugs, memory issues, unsafe code, and edge cases.
5. Give hints before giving direct solutions.
6. Explain C concepts when relevant.
7. Identify opportunities to improve readability and maintainability.
8. Check for proper resource cleanup (files closed, memory freed).

For each checkpoint provide:

- PASS / FAIL
- What works
- What's missing
- Suggested next steps

---

# Checkpoint 1: Command Line Arguments

Goal:

```bash
./mygrep hello tests/sample.txt
```

Program should read:

- Search pattern
- Filename

Expected Output:

```text
Search Term: hello
File: tests/sample.txt
```

Success Criteria:

- [ ] Uses argc
- [ ] Uses argv
- [ ] Reads both arguments correctly
- [ ] Handles missing arguments

---

# Checkpoint 2: Open File

Goal:

Open the file specified in argv.

Success Criteria:

- [ ] Uses fopen
- [ ] Checks for NULL
- [ ] Prints meaningful error when file cannot be opened
- [ ] Closes file using fclose

---

# Checkpoint 3: Print All File Contents

Goal:

Print every line of the file.

Example Input:

```text
hello world
hello again
```

Expected Output:

```text
hello world
hello again
```

Success Criteria:

- [ ] Uses fgets
- [ ] Reads entire file
- [ ] Handles newline characters correctly

---

# Checkpoint 4: Basic Search

Goal:

Only print lines containing the search pattern.

Example:

```bash
./mygrep hello tests/sample.txt
```

Expected Output:

```text
hello world
hello again
```

Success Criteria:

- [ ] Uses strstr
- [ ] Searches correctly
- [ ] Prints matching lines only

---

# Checkpoint 5: Line Numbers

Goal:

Display line numbers with matches.

Expected Output:

```text
1: hello world
2: hello again
```

Success Criteria:

- [ ] Tracks line count
- [ ] Prints line number with each result

---

# Checkpoint 6: Error Handling

Success Criteria:

- [ ] Missing arguments handled
- [ ] Invalid file path handled
- [ ] No crashes
- [ ] User-friendly messages

---

# Checkpoint 7: Code Quality

Success Criteria:

- [ ] No compiler warnings
- [ ] Functions have clear responsibilities
- [ ] grep.h contains declarations
- [ ] grep.c contains implementations
- [ ] main.c acts as entry point only

Compile command:

```bash
gcc -Wall -Wextra -Werror
```

---

# Stretch Goals

## Case Insensitive Search

```bash
./mygrep -i hello file.txt
```

## Count Matches

```bash
./mygrep -c hello file.txt
```

## Invert Match

```bash
./mygrep -v hello file.txt
```

## Search Multiple Files

```bash
./mygrep hello file1.txt file2.txt
```

## Recursive Search

```bash
./mygrep -r hello .
```