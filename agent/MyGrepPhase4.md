# MyGrep Checkpoint 4 - Match Counting

## Goal

Implement support for the `-c` flag.

Normal behavior continues to print matching lines:

```bash
./mygrep hello tests/sample.txt
```

Count behavior prints only the number of matching lines:

```bash
./mygrep -c hello tests/sample.txt
```

Example input:

```text
hello world
hello again
goodbye
HELLO again
```

Case-sensitive count:

```bash
./mygrep -c hello tests/sample.txt
```

Output:

```text
2
```

Case-insensitive count:

```bash
./mygrep -c -i hello tests/sample.txt
./mygrep -i -c hello tests/sample.txt
```

Output:

```text
3
```

---

# Learning Objectives

This checkpoint focuses on:

- Adding another optional flag
- Separating matching from output behavior
- Counting results as lines are read
- Combining flags without duplicated search logic
- Maintaining existing search behavior

---

# Copilot Review Instructions

When reviewing this checkpoint:

1. Do not provide the complete implementation.
2. Act as a code reviewer.
3. Verify all success criteria.
4. Explain flag parsing and count/output interaction.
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

Uses case-sensitive matching and prints matching lines.

---

## Count matches

```bash
./mygrep -c <pattern> <file>
```

Counts case-sensitive matching lines and prints the count only.

---

## Count with case-insensitive matching

```bash
./mygrep -c -i <pattern> <file>
./mygrep -i -c <pattern> <file>
```

Counts matching lines regardless of letter case.

---

## Count with line numbers

Although GNU grep treats `-n` and `-c` differently, this learning project may initially support combining them.

```bash
./mygrep -n -c <pattern> <file>
./mygrep -c -n <pattern> <file>
```

Define the behavior explicitly:

- `-c` prints only the final count.
- `-n` does not print per-line line numbers while `-c` is active.

This keeps count mode output unambiguous and prevents partial count lines from appearing.

If the project is not ready to support flag combinations beyond `-c` and `-i`, reject unsupported combinations with an appropriate usage or option message. Do not silently ignore a recognized flag.

---

# Suggested Design

Consider extending the search function with a count option:

```c
int search_file(const char *pattern,
                const char *filename,
                bool print_line_numbers,
                bool case_insensitive,
                bool count_matches);
```

Keep the matching decision in one place:

```text
read line
 -> test for match
 -> if count mode, increment counter
 -> otherwise, optionally print line number and line
```

Avoid adding a second search loop just for counting.

After the file has been completely read:

- In count mode, print the count once.
- Otherwise, preserve normal line and optional line-number output.

---

# Success Criteria

## Argument Parsing

- [ ] Detects `-c` when provided
- [ ] Detects `-c` when not provided
- [ ] Preserves existing `-n` parsing
- [ ] Preserves existing `-i` parsing
- [ ] Supports `-c -i` and `-i -c`
- [ ] Rejects unknown flags
- [ ] Handles invalid argument counts
- [ ] Parses pattern and filename correctly

---

## Search Behavior

- [ ] Counts matching lines, not matching occurrences within one line
- [ ] Prints only the count in count mode
- [ ] Prints `0` when there are no matches
- [ ] Preserves case-sensitive behavior by default
- [ ] Preserves case-insensitive behavior with `-i`
- [ ] Does not print individual matching lines in count mode
- [ ] Keeps `-n` behavior unchanged outside count mode
- [ ] Does not modify the line or pattern

---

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
    ./mygrep -c -i <pattern> <file>
```

---

## Code Quality

- [ ] No compiler warnings
- [ ] No duplicated search logic
- [ ] No unnecessary global variables
- [ ] `main()` remains focused on argument parsing and dispatch
- [ ] Search and counting behavior remain in `grep.c`
- [ ] Header file contains declarations only

---

# Edge Cases To Test

## Case-Sensitive Count

```bash
./mygrep -c hello tests/sample.txt
```

Should count only exact-case matches.

---

## Case-Insensitive Count

```bash
./mygrep -c -i hello tests/sample.txt
```

Should count `hello`, `HELLO`, and `HeLLo` once per matching line.

---

## Multiple Occurrences On One Line

If one line contains the pattern twice:

```text
hello hello
```

It should contribute `1` to the line count, not `2`.

---

## No Match

```bash
./mygrep -c banana tests/sample.txt
```

Expected:

```text
0
```

---

## Missing File

```bash
./mygrep -c hello fake.txt
```

Expected:

```text
Error: Could not open file fake.txt
```

---

## Missing Arguments

```bash
./mygrep -c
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
- Count mode prints a single matching-line count
- Combined `-c` and `-i` flags work in either order
- Count mode prints `0` when there are no matches
- Program compiles cleanly
- Copilot review passes all checks
- Changes committed to Git

Recommended commit message:

```bash
git commit -m "Add match counting"
```
