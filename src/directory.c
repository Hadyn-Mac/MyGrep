#include "directory.h"
#include "grep.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <windows.h>
#endif

int search_directory(const char *pattern, const char *directory, search_options options)
{
    int exit_code = 0;
    // opendir starts reading the directory and returns a handle used by readdir.
    // The handle must eventually be released with closedir.
    DIR *dir = opendir(directory);
    if (dir == NULL)
    {
        fprintf(stderr, "Error: Could not open directory %s\n", directory);
        return 1;
    }

    struct dirent *entry;
    // This function searches multiple files, so search_file should print each
    // filename before its matching lines (or count).
    options.multiple_files = true;

    // readdir returns one directory entry at a time. It returns NULL when
    // there are no more entries.
    while (true)
    {
        errno = 0;
        entry = readdir(dir);
        if (entry == NULL)
        {
            if (errno != 0)
            {
                fprintf(stderr, "Error: Could not read directory %s: %s\n",
                        directory, strerror(errno));
                exit_code = 1;
            }
            break;
        }

        // Every directory contains these two entries, which are not useful
        // here. In particular, recursing into "." or ".." would loop.
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
        {
            continue;
        }

        // Reserve enough bytes for: directory + "/" + entry name + terminating
        // '\0'. strlen excludes the terminator, hence the extra two bytes.
        size_t path_length = strlen(directory) + strlen(entry->d_name) + 2;

        // malloc returns a pointer to newly allocated memory, or NULL on failure.
        // Each successful allocation below is paired with free(entry_path).
        char *entry_path = malloc(path_length);
        if (entry_path == NULL)
        {
            fprintf(stderr, "Error: Could not allocate path for %s/%s\n",
                    directory, entry->d_name);
            exit_code = 1;
            continue;
        }

        // snprintf writes the combined path without exceeding path_length.
        snprintf(entry_path, path_length, "%s/%s", directory, entry->d_name);

#ifdef _WIN32
        // Windows version: FindFirstFileA retrieves metadata for this path.
        // The trailing "A" means this API uses narrow (char *) strings.
        WIN32_FIND_DATAA entry_data;
        HANDLE find_handle = FindFirstFileA(entry_path, &entry_data);
        if (find_handle == INVALID_HANDLE_VALUE) {
            fprintf(stderr, "Error: Could not access %s\n", entry_path);
            free(entry_path);
            exit_code = 1;
            continue;
        }
        // FindFirstFileA returns a handle that must be closed, even though we
        // only need the metadata for this one path.
        if (!FindClose(find_handle)) {
            fprintf(stderr, "Error: Could not close metadata handle for %s\n",
                    entry_path);
            exit_code = 1;
        }

        DWORD attributes = entry_data.dwFileAttributes;
        DWORD reparse_tag = entry_data.dwReserved0;
        // Windows stores attributes as bit flags. '&' tests whether a flag is
        // present; comparing with zero converts that result to true or false.
        // Symlinks and junctions are reparse points, and must not be followed.
        bool is_link = (attributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0 &&
                       (reparse_tag == IO_REPARSE_TAG_SYMLINK ||
                        reparse_tag == IO_REPARSE_TAG_MOUNT_POINT);
        bool is_directory = (attributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        bool is_regular_file = !is_directory &&
                               (attributes & FILE_ATTRIBUTE_DEVICE) == 0;
#else
        // POSIX version: lstat reads information about the link itself rather
        // than following it. This lets the code skip symlinks before recursing.
        struct stat path_stat;
        if (lstat(entry_path, &path_stat) != 0) {
            fprintf(stderr, "Error: Could not access %s\n", entry_path);
            free(entry_path);
            exit_code = 1;
            continue;
        }
        // These S_IS... macros check the file type recorded in st_mode.
        bool is_link = S_ISLNK(path_stat.st_mode);
        bool is_directory = S_ISDIR(path_stat.st_mode);
        bool is_regular_file = S_ISREG(path_stat.st_mode);
#endif

        // Do not search through links: a directory link could point back to a
        // parent and make recursive traversal repeat forever.
        if (is_link) {
            free(entry_path);
            continue;
        }

        if (is_directory) {
            // Recursively search this child directory. The call gets its own
            // DIR handle; entry_path stays allocated until the call returns.
            int dir_result = search_directory(pattern, entry_path, options);
            free(entry_path);
            if (dir_result != 0) {
                exit_code = 1;
            }
            continue;
        }
        else if (is_regular_file) {
            // Reuse the existing line-matching function instead of duplicating
            // its search logic here.
            int result = search_file(pattern, entry_path, options);
            free(entry_path);
            if (result != 0) {
                exit_code = 1;
            }
        }
        else
        {
            free(entry_path);
        }
    }

    // Release the directory handle after all entries have been processed.
    if (closedir(dir) != 0)
    {
        fprintf(stderr, "Error: Could not close directory %s\n", directory);
        exit_code = 1;
    }

    return exit_code;
}