# MyGrep Checkpoint 7 - Recursive Directory Search

## Goal

Add the `-r` flag to recursively search files inside a directory and its subdirectories.

Example:

```bash
./mygrep -r hello tests
```

The program searches files directly inside `tests` and all nested directories.

---

# Learning Objectives

- Traversing directories and nested subdirectories
- Distinguishing files from directories
- Building and passing file paths safely
- Reusing the existing search behavior for discovered files
- Handling inaccessible directories and files without stopping the whole search
- Avoiding recursion loops caused by directory links

---

# Requirements

## Recursive Search

```bash
./mygrep -r <pattern> <directory>
```

- Search all regular files directly inside the directory.
- Search all regular files in its subdirectories, at any depth.
- Do not filter by file extension; attempt to search every regular file.
- Process entries in the order provided by the directory traversal API.

## Existing File Operands

With `-r`, an operand may be a file or a directory:

```bash
./mygrep -r hello tests/sample.txt
./mygrep -r hello tests
./mygrep -r hello tests/sample.txt tests
```

An explicit file is searched once when encountered as an operand. A directory is traversed recursively.

Without `-r`, existing behavior remains: each operand is treated as a file, not a directory.

## Combine With Existing Options

The existing options continue to work with recursive search:

```bash
./mygrep -r -n hello tests
./mygrep -r -i hello tests
./mygrep -r -c hello tests
./mygrep -r -v hello tests
./mygrep -r -c -v -i hello tests
```

Options may appear in any order before the pattern.

---

# Output Rules

Recursive search always prints the path of each searched file before its output, even when only one file matches.

## Normal Output

```text
tests/sample.txt:hello world
tests/nested/other.txt:hello again
```

## Line Numbers

With `-n`, include the line number after the path:

```text
tests/sample.txt:1:hello world
tests/nested/other.txt:3:hello again
```

Line numbers restart at `1` for each file.

## Count Mode

With `-c`, print one count for each searched file, including files with zero matches:

```text
tests/sample.txt:2
tests/nested/other.txt:0
```

With `-v -c`, count non-matching lines for each file.

---

# Directory and Error Handling

- Continue searching other entries after an unreadable file or directory.
- Report the path that could not be opened or traversed.
- Return a nonzero exit status if any requested file or directory could not be processed, while still attempting the remaining entries.
- Close every opened file and release any allocated path memory.
- Do not follow symbolic links or directory links while recursing; this prevents cycles.
- Treat files as text for this phase. Binary-file detection is out of scope.

Use a directory-enumeration API supported by the project's compiler and target platform. Keep platform-specific traversal code isolated so the search and matching code can remain reusable.

---

# Argument Parsing

The command format is:

```text
./mygrep [options] <pattern> <file-or-directory> [additional operands...]
```

Recognize `-r` as an option before the pattern. Reject unknown options; do not treat them as patterns or path operands.

Invalid argument counts must display usage:

```text
Usage:
    ./mygrep [options] <pattern> <file-or-directory> [operand ...]
```

---

# Suggested Design

Keep responsibilities separate:

- `main()` parses flags and dispatches each file or directory operand.
- A directory traversal function identifies entries and recursively visits subdirectories.
- The existing file-search function searches one file using the existing options.

Reuse the file-search function for every discovered file. Do not copy the matching loop into the directory traversal code.

Use the platform's path utilities or carefully sized/dynamically allocated path storage. Do not combine arbitrary paths and filenames into a fixed-size buffer without checking capacity.

---

# Success Criteria

## Argument Parsing

- [ ] Recognizes `-r`
- [ ] Supports `-r` with existing options in any order before the pattern
- [ ] Supports one or more file or directory operands
- [ ] Rejects unknown options
- [ ] Displays usage for missing arguments

## Directory Traversal

- [ ] Searches files directly inside a directory
- [ ] Searches files in nested subdirectories
- [ ] Supports multiple file and directory operands
- [ ] Does not filter files by extension
- [ ] Does not follow directory links
- [ ] Uses the existing search logic for each file

## Output

- [ ] Prefixes recursive results with the searched file path
- [ ] Prints path and line number with `-n`
- [ ] Prints one path-prefixed count per file with `-c`
- [ ] Counts non-matching lines with `-v -c`
- [ ] Resets line numbers for each file
- [ ] Keeps non-recursive Phase 6 output behavior unchanged

## Error Handling and Quality

- [ ] Reports file and directory errors with their paths
- [ ] Continues after an individual traversal or file error
- [ ] Returns nonzero if any operand could not be processed
- [ ] Closes files and releases allocated memory
- [ ] Avoids unchecked fixed-size path construction
- [ ] Compiles cleanly with `gcc -Wall -Wextra -Werror`
- [ ] Matching logic is not duplicated

---

# Edge Cases To Test

## Nested Directory

Create a directory containing files at multiple depths and confirm all are searched.

## Multiple Operands

```bash
./mygrep -r hello tests/sample.txt tests/nested
```

The explicit file and all files below the directory should be searched.

## Recursive Count

```bash
./mygrep -r -c hello tests
```

Each file should have its own path-prefixed count, including zero.

## Missing Operand Among Valid Operands

```bash
./mygrep -r hello missing.txt tests
```

The error should be reported and the valid directory should still be searched.

## Deep Directory

Verify traversal works across several nested levels.

## No Matching Lines

Files with no matches should produce no normal output and a zero count in `-c` mode.

## No Directory Loops

If a directory link points to an ancestor, traversal must not follow it.

---

# Definition Of Done

Checkpoint is complete when:

- Existing Phase 1 through Phase 6 behavior still works
- `-r` searches files in the requested directory tree
- Existing options work during recursive search
- Output identifies each searched file
- Errors do not prevent searching remaining operands
- Directory links cannot cause infinite traversal
- Program compiles cleanly with `gcc -Wall -Wextra -Werror`
- Copilot review passes all checks
- Changes committed to Git

Recommended commit message:

```bash
git commit -m "Add recursive directory search"
```
