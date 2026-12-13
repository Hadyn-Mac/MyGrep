#include "grep.h"
#include <stddef.h> 
#include <stdio.h>
#include <string.h>
#include "directory.h"
#include <sys/stat.h>

int main(int argc, char *argv[])
{
    const int expected_argc_min = 3;

    typedef struct {
        const char *name;
        const char *description;
    } option_description;

    static const option_description usage_options[] = {
        {"-n", "Print line numbers"},
        {"-i", "Ignore case"},
        {"-c", "Count only"},
        {"-v", "Invert match"},
        {"-r", "Recursive search in directories"}
    };

    const int available_options_count = sizeof(usage_options) / sizeof(usage_options[0]);

    //find where the pattern is defined in the arguments, it should be the first argument that does not start with a dash
    int pattern_index = 1;

    while (pattern_index < argc && argv[pattern_index][0] == '-')
    {
        // Parse option
        pattern_index++;
    }
    // Check amount of files specified, there should be at least one file specified after the pattern
    const int file_count = argc - pattern_index - 1; // Subtract 1 for the pattern argument

    const int file_index_start = pattern_index + 1;

    // Validate argument counts after identifying the pattern and files.
    if (argc < expected_argc_min ||
        file_count < 1 ||
        argc > expected_argc_min + available_options_count + (file_count - 1)) {
        fprintf(stderr, "Usage:\n");
        fprintf(stderr, "    %s [options] <pattern> <file(s)>\n", argv[0]);
        fprintf(stderr, "\nOptions:\n");
        for (int i = 0;i < available_options_count; i++) 
        {
            fprintf(stderr, "    %-5s %s\n",
                    usage_options[i].name,
                    usage_options[i].description);
        }
        return 1;
    }

    search_options options = {
        .print_line_numbers = false,
        .case_insensitive = false,
        .count_only = false,    
        .invert_match = false,
        .multiple_files = file_count > 1,
        .recursive = false
    };

    //make sure a valid option was passed in, if not, print an error message and exit
    for (int i = 1; i < pattern_index; i++) {
        if (strcmp(argv[i], "-n") == 0) {
            options.print_line_numbers = true;
        } else if (strcmp(argv[i], "-i") == 0) {
            options.case_insensitive = true;
        } else if (strcmp(argv[i], "-c") == 0) {
            options.count_only = true;
        } else if (strcmp(argv[i], "-v") == 0) {
            options.invert_match = true;
        } else if (strcmp(argv[i], "-r") == 0) {
            options.recursive = true;
        } else {
            fprintf(stderr, "Unknown option: %s\n", argv[i]);
            return 1;
        }
    }

    // Set this after parsing so the -r option has been read.
    options.multiple_files = file_count > 1 || options.recursive;

    int exit_code = 0;

    // Call search_file for each file
    for (int i = 0; i < file_count; i++)
    {
        int result = 0;
        const char *filename = argv[file_index_start + i];
        struct stat path_stat;
        if (stat(filename, &path_stat) != 0) {
            fprintf(stderr, "Error: Could not access %s\n", filename);
            exit_code = 1;
            continue;
        }
        if (S_ISDIR(path_stat.st_mode) && options.recursive) {
            // If it's a directory, call search_directory
            int dir_result = search_directory(argv[pattern_index], filename, options);
            if (dir_result != 0) {
                exit_code = dir_result;
            }
            continue;
        }
        else if (S_ISREG(path_stat.st_mode)) {
            // If it's a regular file, call search_file
            int result = search_file(argv[pattern_index], filename, options);
            if (result != 0) {
                exit_code = result;
            }
        }
        else {
            fprintf(stderr, "Error: %s is not a regular file or directory\n", filename);
            exit_code = 1;
            continue;
        }
        
        if (result != 0) {
            exit_code = result;
        }
    }

    return exit_code;
}