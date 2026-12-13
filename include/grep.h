#ifndef GREP_H
#define GREP_H

#include <stdbool.h>

typedef struct {
    bool print_line_numbers;
    bool case_insensitive;
    bool count_only;
    bool invert_match;
    bool multiple_files;
    bool recursive;
} search_options;

int search_file(const char *pattern, const char *filename, search_options options);
bool stringCompare(const char *str1, const char *str2, search_options options);
#endif