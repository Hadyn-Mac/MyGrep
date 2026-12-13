# MyGrep Checkpoint 6 - Multiple Files

## Goal

Search the same pattern across multiple files and identify which file contains each match.

Basic single-file behavior continues to work:

```bash
./mygrep hello tests/sample.txt
```

Multiple-file behavior:

```bash
./mygrep hello tests/file1.txt tests/file2.txt
```

Example output:

```text
tests/file1.txt:hello world
tests/file2.txt:hello again
```

## Learning Objectives

- Parsing variable-length positional arguments
- Distinguishing options from filenames
- Searching one pattern across multiple files
- Using filenames in output
- Handling missing files without stopping other files
- Keeping count and line-number behavior predictable

---

# Requirements

## Supported Search Formats

### One file

```bash
./mygrep hello tests/sample.txt
```

Existing single-file output remains unchanged.

### Multiple files

```bash
./mygrep hello tests/file1.txt tests/file2.txt
```

Print matching lines with their source filenames.

### Combined options

Existing options remain available:

```bash
./mygrep -n hello file1.txt file2.txt
./mygrep -i hello file1.txt file2.txt
./mygrep -c hello file1.txt file2.txt
./mygrep -v hello file1.txt file2.txt
```

Options may appear before the pattern and may be combined in any supported order.

---

# Output Rules

## Normal Multi-File Output

Prefix every printed match with the filename:

```text
file1.txt:hello world
file2.txt:hello again
```

Use a colon between the filename and line text.

## Line Numbers

With `-n`, include the line number after the filename:

```text
file1.txt:1:hello world
file2.txt:2:hello again
```

## Count Mode

With `-c`, print one count for each file rather than one global count:

```text
file1.txt:2
file2.txt:1
```

Count `-v` as the number of non-matching lines.

Count mode and line numbers combine as follows:

- `-c` prints only counts.
- `-n` does not print individual line numbers while `-c` is active.

## Single-File Behavior

Without `-c`, output from a single file must continue to use the existing format:

```text
hello world
1: hello world
```

It must not gain a filename prefix.

---

# Argument Parsing

The required argument groups are:

```text
[zero or more options] <pattern> <file> [additional files...]
```

Do not treat unknown flags as patterns or filenames.

Examples:

```bash
./mygrep -n -i hello file1.txt file2.txt
./mygrep -c -v hello file1.txt file2.txt
```

Invalid argument counts must display usage.

Recommended usage text:

```text
Usage:
    ./mygrep [options] <pattern> <file> [file ...]
```

---

# Search Behavior

## Multiple Files

- Process each filename in command-line order
- Apply the same options to every file
- Print the filename before each matching line
- Continue processing later files if one file cannot be opened
- Print `Error: Could not open file <filename>` for each missing file

## Count Mode

- Count matching lines independently for each file
- Print `0` for a file with no matches
- Apply `-v` when counting non-matching lines

## Line Numbers

- Line numbers restart at `1` for each file
- Filename prefixes are followed by the source line number

## Existing Behavior

Preserve:

- Case-sensitive matching by default
- Case-insensitive `-i`
- Match counting with `-c`
- Invert matching with `-v`
- Proper file closing
- No modification of the pattern or input lines

---

# Suggested Design

Keep file-level behavior in `grep.c`, while `main()` owns argument parsing and dispatch.

Possible options:

```c
typedef struct {
    bool print_line_numbers;
    bool case_insensitive;
    bool count_only;
    bool invert_match;
} search_options;
```

Search one file at a time. Pass an additional flag or filename to a search function:

```c
int search_file(const char *pattern,
                const char *filename,
                search_options options,
                bool print_filename);
```

Or keep the existing `search_file` signature and add a separate function that dispatches across filenames.

Do not duplicate the matching loop for each option combination.

---

# Success Criteria

## Argument Parsing

- [ ] Supports one file
- [ ] Supports two or more files
- [ ] Preserves existing option parsing
- [ ] Supports existing options in combinations
- [ ] Rejects unknown flags
- [ ] Handles missing arguments
- [ ] Processes filenames in command-line order

## Multiple-File Output

- [ ] Prefixes normal matches with filenames
- [ ] Prefixes line-numbered matches with filenames
- [ ] Prints one count per file in count mode
- [ ] Handles `-v -c` per file
- [ ] Preserves single-file output format

## Error Handling

- [ ] Missing files report `Error: Could not open file <filename>`
- [ ] The program continues with later files after an open failure
- [ ] Invalid argument counts display usage
- [ ] Every opened file is closed
- [ ] The program exits gracefully

## Code Quality

- [ ] No compiler warnings
- [ ] Matching logic is not duplicated
- [ ] Option handling remains in `main()`
- [ ] Search behavior remains in `grep.c`
- [ ] Header file contains declarations only

---

# Edge Cases To Test

## Two Files

```bash
./mygrep hello file1.txt file2.txt
```

Both matching lines should include filenames.

## Two Files With Line Numbers

```bash
./mygrep -n hello file1.txt file2.txt
```

Line numbers should restart for each file.

## Multiple Files With Count

```bash
./mygrep -c hello file1.txt file2.txt
```

One count should be printed per file.

## Multiple Files With Invert Count

```bash
./mygrep -c -v hello file1.txt file2.txt
```

Each count should represent the non-matching lines in that file.

## Missing File Among Valid Files

```bash
./mygrep hello fake.txt file2.txt
```

The missing-file error should print, and `file2.txt` should still be searched.

## Single File

```bash
./mygrep hello tests/sample.txt
```

Should retain the original output format with no filename prefix.

---

# Definition Of Done

Checkpoint is complete when:

- Existing Phase 1 through Phase 5 behavior still works
- Single-file output remains backward-compatible
- Multiple-file matches include filenames
- Multi-file line numbers restart per file
- Multi-file count mode prints one count per file
- Missing files do not stop later files from being searched
- Program compiles cleanly with `gcc -Wall -Wextra -Werror`
- Copilot review passes all checks
- Changes committed to Git

Recommended commit message:

```bash
git commit -m "Add multiple file support"
```
