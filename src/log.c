#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include "../include/log.h"

FILE* fd_debug = NULL;

void init_logging() {
    fd_debug = fdopen(3, "w");
}

const char* const level_to_str[] = {
    [LOG_DEBUG]   = "DEBUG",
    [LOG_INFO]    = "INFO",
    [LOG_NOTICE]  = "NOTICE",
    [LOG_WARNING] = "WARNING",
    [LOG_ERROR]   = "ERROR",
    [LOG_CRITICAL]= "CRITICAL"
};

void log(enum LogLevel level, const char* msg, ...) {
    va_list list;
    va_start(list, msg);
    va_list list2;
    va_copy(list2, list);

    if (level == LOG_ERROR || level == LOG_CRITICAL) {
        fprintf(stderr, "[%s]      ", level_to_str[level]);
        vfprintf(stderr, msg, list);
        if (msg[strlen(msg) - 1] != '\n') {
            fprintf(stderr, "\n");
        }
    } else {
        fprintf(stderr, "[%s]      ", level_to_str[level]);
        vfprintf(stderr, msg, list);
        if (msg[strlen(msg) - 1] != '\n') {
            fprintf(stderr, "\n");
        }
    }

    goto_no_fddebug:

}
