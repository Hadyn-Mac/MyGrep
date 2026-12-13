#include "grep.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int search_file(const char *pattern, const char *filename, search_options options)
{
    FILE *fptr = fopen(filename, "r");
    if (fptr == NULL)
    {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        return 1;
    }

    //copy down the current pattern to a temporary variable so we can modify it if case insensitive is set
    char temp_pattern[256]; 
    strncpy(temp_pattern, pattern, sizeof(temp_pattern) - 1);
    temp_pattern[sizeof(temp_pattern) - 1] = '\0';
    if (options.case_insensitive)
    {
       for (int i = 0; temp_pattern[i]; i++)
       {
           temp_pattern[i] = (char)tolower((unsigned char)temp_pattern[i]);
       }
    }

    char line[256];
    int lineNumber = 0;
    int matchCount = 0;
    bool output_needs_newline = false;
    while (fgets(line, sizeof(line), fptr))
    {
        lineNumber++;
        if (stringCompare(line, temp_pattern, options))
        {
            if(options.count_only)
            {   
                matchCount++;
                continue;
            }

            if (options.multiple_files)
            {
                printf("%s:", filename);
            }

            if (options.print_line_numbers)
            {
                if (options.multiple_files)
                {
                    printf("%d:", lineNumber);
                }
                else
                {
                    printf("%d: ", lineNumber);
                }
            }

            fputs(line, stdout);
            size_t line_length = strlen(line);
            output_needs_newline = line_length > 0 && line[line_length - 1] != '\n';
        }
    }

    if (options.multiple_files && output_needs_newline)
    {
        putchar('\n');
    }

    if(options.count_only)
    {
        // If count_only is set, print the match count instead of matching lines
        if (options.multiple_files)
        {
            printf("%s:%d\n", filename, matchCount);
        }
        else
        {
            printf("%d\n", matchCount);
        }
    }

    fclose(fptr);

    return 0;
}

bool stringCompare(const char *str1, const char *str2, search_options options)
{
    //copy down the current line to a temporary variable so we can modify it if case insensitive is set
    char temp_line[256]; 
    strncpy(temp_line, str1, sizeof(temp_line) - 1);
    temp_line[sizeof(temp_line) - 1] = '\0';
    if (options.case_insensitive)
    {
       for (int i = 0; temp_line[i]; i++)
       {
           temp_line[i] = (char)tolower((unsigned char)temp_line[i]);
       }
    }
    //if invert match is set, return true if the pattern is not found in the line, otherwise return true if the pattern is found in the line
    if (options.invert_match)
    {
        return strstr(temp_line, str2) == NULL;
    }
    return strstr(temp_line, str2) != NULL;
    
}
