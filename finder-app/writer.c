#include <stdarg.h>
#include <syslog.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h> // For stat and mkdir
#include <sys/types.h> // For mode_t
#include <string.h>
#include <errno.h>

#define TAG "WRITER_APP"
#define WRITER_LOG_INIT() openlog("WRITER LOG", LOG_PID | LOG_CONS, LOG_USER)
#define WRITER_LOG_CLOSE() closelog()
#define WRITER_LOG_INFO(format, ...) syslog(LOG_INFO, "[%s INFO %s:%d] " format, TAG, __FILE__, __LINE__, ##__VA_ARGS__)
#define WRITER_LOG_DEBUG(format, ...) syslog(LOG_DEBUG, "[%s DEBUG %s:%d] " format, TAG, __FILE__, __LINE__, ##__VA_ARGS__)
#define WRITER_LOG_ERROR(format, ...) syslog(LOG_ERR, "[%s ERROR %s:%d] " format, TAG, __FILE__, __LINE__, ##__VA_ARGS__)

static inline void create_directory(char *path); 

static inline void create_directory(char *path) 
{
    mode_t mode = 0755; // Permissions for the new directory (rwxr-xr-x)

    if(path == NULL) {
        WRITER_LOG_ERROR("PATH is NULL\n");
        return;
    }

    char *dup_path = strdup(path); // Duplicate the path to modify
    if (dup_path == NULL) {
        WRITER_LOG_ERROR("strdup failed");
        return;
    }

    char *p = dup_path;
    // Skip leading slashes
    while (*p == '/') {
        p++;
    }

    char *slash;
    while ((slash = strchr(p, '/')) != NULL) {
        *slash = '\0'; // Temporarily null-terminate to get current directory component

        if (mkdir(dup_path, mode) != 0) {
            if (errno != EEXIST) { // If error is not "already exists"
                WRITER_LOG_ERROR("mkdir failed");
                free(dup_path);
                return;
            }
        }
        *slash = '/'; // Restore the slash
        p = slash + 1; // Move to the next component
    }

    // Create the final directory
    if (mkdir(dup_path, mode) != 0) {
        if (errno != EEXIST) {
            WRITER_LOG_ERROR("mkdir failed");
            free(dup_path);
            return;
        }
    }

    free(dup_path);
    
    WRITER_LOG_INFO("Directory %s created or already exists\n", path);
}

int main(int argc, char *argv[])
{
    WRITER_LOG_INIT();

    WRITER_LOG_INFO("Number of arguments: %d\n", argc);

    if (argc != 3) {
        WRITER_LOG_ERROR("Usage: %s <FILE_PATH_AND_NAME> <TEXT>\n", argv[0]);
        WRITER_LOG_CLOSE();
        return EXIT_FAILURE;
    }

    char *file_path = argv[1];
    char *text_to_write = argv[2];

    WRITER_LOG_DEBUG("File path: %s\n", file_path);
    WRITER_LOG_DEBUG("Text to write: %s\n", text_to_write);

    WRITER_LOG_DEBUG("Extract directory path...");
    char *last_slash = strrchr(file_path, '/');
    if (last_slash != NULL) {
        char dir_path[256];
        strncpy(dir_path, file_path, last_slash - file_path);
        dir_path[last_slash - file_path] = '\0';

        WRITER_LOG_DEBUG("Directory path is %s", dir_path);
        create_directory(dir_path);
    }

    WRITER_LOG_DEBUG("Creating file %s", file_path);

    FILE *file = fopen(file_path, "w+");
    if (file == NULL) 
    {
        WRITER_LOG_ERROR("Failed to open file: %s\n", file_path);
        return EXIT_FAILURE;
    }

    WRITER_LOG_DEBUG("Writing %s to %s", text_to_write, file_path);

    size_t bytes_written = fwrite(text_to_write, sizeof(char), strlen(text_to_write), file);
    if (bytes_written < strlen(text_to_write)) 
    {
        WRITER_LOG_ERROR("Failed to write all data to file: %s\n", file_path);
        fclose(file);
        return EXIT_FAILURE;
    }
    fclose(file);
    
    WRITER_LOG_CLOSE();
    return 0;
}