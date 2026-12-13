# MyGrep Checkpoint 5 - Invert Match

## Goal

Implement support for the `-v` (invert match) flag.

Normal behavior continues to print matching lines:

```bash
./mygrep hello tests/sample.txt
```

Invert behavior prints only lines that do not match the pattern:

```bash
./mygrep -v hello tests/sample.txt
```

Example input:

```text
hello world
hello again
goodbye
HELLO again
```

Case-sensitive invert:

```bash
./mygrep -v hello tests/sample.txt
```

Output:

```text
goodbye
```

Case-insensitive invert:

```bash
./mygrep -v -i hello tests/sample.txt
./mygrep -i -v hello tests/sample.txt
```

Output:

```text
goodbye
```

---

# Learning Objectives

- Adding another optional flag
- Negating a match decision
- Combining invert mode with existing options
- Preserving one matching implementation
- Defining interactions clearly for combined flags

---

# Requirements

## Normal search

```bash
./mygrep <pattern> <file>
```

Uses case-sensitive matching and prints matching lines.

## Invert match

```bash
./mygrep -v <pattern> <file>
```

Prints only lines that do not contain the pattern, using case-sensitive matching.

## Invert with case-insensitive matching

```bash
./mygrep -v -i <pattern> <file>
./mygrep -i -v <pattern> <file>
```

Prints lines that do not contain the pattern regardless of letter case.

## Invert with line numbers

`-n` and `-v` may be combined in any order:

```bash
./mygrep -n -v <pattern> <file>
./mygrep -v -n <pattern> <file>
```

In invert mode, matching is negated and each printed non-matching line includes its original source line number.

## Invert with count

Count mode takes precedence for output:

- `-v -c` and `-c -v` count non-matching lines.
- `-c` prints only the final count.
- `-n` does not print per-line line numbers while `-c` is active.

Examples:

```bash
./mygrep -v -c hello tests/sample.txt
./mygrep -c -v hello tests/sample.txt
./mygrep -v -c -i hello tests/sample.txt
```

## Suggested Design

Keep the existing matching decision in one place:

```text
read line
 -> test for match
 -> if invert mode, negate the match result
 -> if count mode, increment for the final result
 -> otherwise, optionally print the line number and line
```

Suggested option fields:

```c
typedef struct {
    bool print_line_numbers;
    bool case_insensitive;
    bool count_only;
    bool invert_match;
} search_options;
```

Do not add a separate search loop for invert mode.

---

# Success Criteria

## Argument Parsing

- [ ] Detects `-v` when provided
- [ ] Detects `-v` when not provided
- [ ] Preserves existing `-n`, `-i`, and `-c` parsing
- [ ] Supports `-v -i` and `-i -v`
- [ ] Supports `-v -n` and `-n -v`
- [ ] Supports `-v -c` and `-c -v`
- [ ] Rejects unknown flags
- [ ] Handles invalid argument counts
- [ ] Parses pattern and filename correctly

## Search Behavior

- [ ] Prints only non-matching lines in invert mode
- [ ] Preserves case-sensitive behavior by default
- [ ] Supports case-insensitive invert matching
- [ ] Adds line numbers in combined `-v -n` mode
- [ ] Counts non-matching lines in combined `-v -c` mode
- [ ] Prints `0` in count mode when every line matches
- [ ] Prints only the count in count mode
- [ ] Does not modify the line or pattern

## Error Handling

- [ ] Invalid argument count handled
- [ ] Usage message displayed
- [ ] Unknown flags do not get treated as patterns
- [ ] Program exits gracefully
- [ ] Missing files report `Error: Could not open file`
- [ ] File is closed properly

Example usage text:

```text
Usage:
    ./mygrep <pattern> <file>
    ./mygrep -n <pattern> <file>
    ./mygrep -i <pattern> <file>
    ./mygrep -i -n <pattern> <file>
    ./mygrep -c <pattern> <file>
    ./mygrep -v <pattern> <file>
```

## Code Quality

- [ ] No compiler warnings
- [ ] No duplicated search logic
- [ ] No unnecessary global variables
- [ ] `main()` remains focused on argument parsing and dispatch
- [ ] Search behavior remains in `grep.c`
- [ ] Header file contains declarations only

---

# Edge Cases To Test

## Case-Sensitive Invert

```bash
./mygrep -v hello tests/sample.txt
```

Should print only lines that do not contain lowercase `hello`.

## Case-Insensitive Invert

```bash
./mygrep -v -i hello tests/sample.txt
```

Should exclude `hello`, `HELLO`, and `HeLLo` lines.

## Invert With Line Numbers

```bash
./mygrep -n -v hello tests/sample.txt
```

Non-matching lines should include their original source line numbers.

## Invert With Count

```bash
./mygrep -v -c hello tests/sample.txt
```

Should print the number of lines that do not match the pattern.

## Combined Invert Count And Case Insensitive

```bash
./mygrep -v -c -i hello tests/sample.txt
```

Should count only lines that do not contain the pattern in any letter case.

## No Non-Matching Lines

If every line contains the pattern:

```bash
./mygrep -v -c hello tests/all_hello.txt
```

Expected:

```text
0
```

## Missing File

```bash
./mygrep -v hello fake.txt
```

Expected:

```text
Error: Could not open file fake.txt
```

## Missing Arguments

```bash
./mygrep -v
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
- Case-insensitive matching still works
- Match counting still works
- `-v` prints only non-matching lines
- Combined invert, count, case-insensitive, and line-number forms behave according to the definitions above
- Program compiles cleanly with `gcc -Wall -Wextra -Werror`
- Copilot review passes all checks
- Changes committed to Git

Recommended commit message:

```bash
git commit -m "Add invert match support"
```
