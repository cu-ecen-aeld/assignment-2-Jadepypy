// Write a C application “writer” (finder-app/writer.c)  which can be used as an alternative to the “writer.sh” test script created in assignment1 and using File IO as described in LSP chapter 2.  See the Assignment 1 requirements for the writer.sh test script and these additional instructions:
// One difference from the write.sh instructions in Assignment 1:  You do not need to make your "writer" utility create directories which do not exist.  You can assume the directory is created by the caller.
// Setup syslog logging for your utility using the LOG_USER facility.
// Use the syslog capability to write a message “Writing <string> to <file>” where <string> is the text string written to file (second argument) and <file> is the file created by the script.  This should be written with LOG_DEBUG level.
// Use the syslog capability to log any unexpected errors with LOG_ERR level
#include <syslog.h>
#include <stdio.h>
#include <libgen.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
// takes in two arguments, one is file path and the other is the content written to the file

void create_dir(char *dir) {
    char temp[512];
    
    snprintf(temp, sizeof(temp), "%s", dir);
    char *p = temp;
    for (p = p + 1; *p != '\0'; p++) {
        if (*p == '/'){
            *p = '\0';
            mkdir(temp, 0775);
            *p = '/';
        }
    }
    mkdir(temp, 0775);
}

int main(int argc, char const *argv[])
{
    if (argc != 3) {
        printf("Usage writer WRITEDIR WRITESTR");
        return 1;
    }
    
    openlog("writer", LOG_PID, LOG_USER);
        
    char *path = strdup(argv[1]);
    if (!path)
       return 1;
    char *dir = dirname(path);  
    create_dir(dir);
    free(path);

    syslog(LOG_DEBUG, "writing %s to file %s", argv[2], argv[1]);
    FILE *fs = fopen(argv[1], "w");
    if (fs == NULL) {
        perror("fail to create file");
        syslog(LOG_ERR, "fail to create file %s", argv[1]);
        return 1;
    }
    fprintf(fs, "%s", argv[2]); 
    fclose(fs);

    closelog();
    return 0;
}
