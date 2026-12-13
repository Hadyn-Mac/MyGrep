# MyGrep Checkpoint 2 - Optional Line Numbers

## Goal

Implement support for the `-n` flag.

Current behavior:

```bash
./mygrep hello tests/sample.txt
```

Output:

```text
1: hello world
2: hello again
```

New behavior:

```bash
./mygrep hello tests/sample.txt
```

Output:

```text
hello world
hello again
```

And:

```bash
./mygrep -n hello tests/sample.txt
```

Output:

```text
1: hello world
2: hello again
```

---

# Learning Objectives

This checkpoint focuses on:

- Command line argument parsing
- Optional program behavior
- Boolean flags
- Function design
- Keeping main() small and readable

---

# Copilot Review Instructions

When reviewing this checkpoint:

1. Do not provide the complete implementation.
2. Act as a code reviewer.
3. Verify all success criteria.
4. Explain argument parsing issues.
5. Suggest improvements without rewriting the project.
6. Point out edge cases.
7. Verify the code still compiles cleanly with:

```bash
gcc -Wall -Wextra -Werror
```

---

# Requirements

Support two valid command formats:

## Without line numbers

```bash
./mygrep hello tests/sample.txt
```

Expected output:

```text
hello world
hello again
```

---

## With line numbers

```bash
./mygrep -n hello tests/sample.txt
```

Expected output:

```text
1: hello world
2: hello again
```

---

# Suggested Design

Consider introducing a flag:

```c
int showLineNumbers;
```

The search function should receive everything it needs rather than relying on global variables.

The implementation should make it obvious whether line numbers are enabled.

---

# Success Criteria

## Argument Parsing

- [ ] Detects when "-n" is provided
- [ ] Detects when "-n" is not provided
- [ ] Parses pattern correctly
- [ ] Parses filename correctly

---

## Search Behavior

- [ ] Prints matching lines
- [ ] Omits line numbers by default
- [ ] Shows line numbers when requested

---

## Error Handling

- [ ] Invalid argument count handled
- [ ] Usage message displayed
- [ ] Program exits gracefully

Example:

```bash
Usage:
    ./mygrep <pattern> <file>

or

    ./mygrep -n <pattern> <file>
```

---

## Code Quality

- [ ] No compiler warnings
- [ ] No duplicated search logic
- [ ] No unnecessary global variables
- [ ] File closed properly
- [ ] Header file contains declarations only

---

# Edge Cases To Test

## Match Exists

```bash
./mygrep hello tests/sample.txt
```

Expected:

```text
hello world
hello again
```

---

## No Match

```bash
./mygrep banana tests/sample.txt
```

Expected:

```text
(no output)
```

---

## Missing File

```bash
./mygrep hello fake.txt
```

Expected:

```text
Error opening file
```

---

## Missing Arguments

```bash
./mygrep
```

Expected:

```text
Usage message
```

---

# Definition of Done

Checkpoint is complete when:

- Basic grep functionality still works
- Optional line numbers work
- Program compiles cleanly
- Copilot review passes all checks
- Changes committed to Git

Recommended commit message:

```bash
git commit -m "Add optional line number support"
```