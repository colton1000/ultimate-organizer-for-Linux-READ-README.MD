#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

// Function to create a directory if it doesn't exist
void create_dir(const char *name) {
    struct stat st = {0};
    if (stat(name, &st) == -1) {
        mkdir(name, 0700); // 0700 gives the user full permissions
    }
}

int main() {
    struct dirent *entry;
    DIR *dp = opendir("."); // Open current directory

    if (dp == NULL) {
        perror("Could not open directory");
        return 1;
    }

    printf("Starting organization...\n");

    while ((entry = readdir(dp))) {
        // Skip folders and hidden files (starting with '.')
        if (entry->d_type == DT_REG) {
            char *filename = entry->d_name;
            char *dot = strrchr(filename, '.'); // Find the last dot in the name

            if (dot && dot != filename) {
                char *ext = dot + 1; // Get the extension (e.g., "jpg")

                // 1. Create a folder named after the extension
                create_dir(ext);

                // 2. Build the new path (e.g., "jpg/photo.jpg")
                char new_path[512];
                snprintf(new_path, sizeof(new_path), "%s/%s", ext, filename);

                // 3. Move the file
                if (rename(filename, new_path) == 0) {
                    printf("Moved: %s -> %s/\n", filename, ext);
                } else {
                    perror("Error moving file");
                }
            }
        }
    }

    closedir(dp);
    printf("Done! Your files are organized.\n");
    return 0;
}
