#define _POSIX_C_SOURCE 200809L

#include "edu_logger.h"
#include <pthread.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <execinfo.h>

#define BACKTRACE_FRAMES 64
#define DATA_TIME_SIZE 24

static error_level get_error_level_from_string(const char *str);
static const char *level_to_string(error_level level);
static void format_time_utc(const struct timespec *ts, char *out, size_t n);
static int check_error_level(const char* level);

static error_logger *logger = NULL;
static FILE *log_file = NULL;
static pthread_mutex_t log_mutex = PTHREAD_MUTEX_INITIALIZER;


int logger_init(const char *file_name, const char *level) {

    if (file_name == NULL) {
        return ERROR_LOG_INIT_WRONG_PARAMETER;
    }

    if (check_error_level(level) != 0) {
        return ERROR_LOG_INIT_WRONG_PARAMETER;
    }

    if (logger == NULL) {
        log_file = fopen(file_name, "a");
        if (log_file == NULL) {
            return ERROR_LOG_FILE_OPEN_OR_CREATE;
        }

        error_logger *l = malloc(sizeof(*logger));
        if (l == NULL) {
            fclose(log_file);
            return ERROR_MEM_ALLOC_LOGGER_FAILED;
        }

        l->log_file = log_file;
        l->specified_level = get_error_level_from_string(level);
        logger = l;
    }

    return OK;
}

int write_log(const error_level level, const char* file_name, const int line, const char* func, const char* fmt, ...) {
    if (logger == NULL) {
        fprintf(stderr, "Logger is not initialized to use it.\n");
        return ERROR_LOG_IS_NOT_INITIALIZED;
    }

    if (level < logger->specified_level) {
        return OK;
    }

    if (fmt == NULL) {
        fprintf(stderr, "Logger is used with a wrong parameter.\n");
        return ERROR_LOG_USE_WRONG_PARAMETER;
    }

    struct timespec time_now;
    timespec_get(&time_now, TIME_UTC);
    char time_string[DATA_TIME_SIZE];
    format_time_utc(&time_now, time_string, sizeof(time_string));
    va_list ap;
    va_start(ap, fmt);
    const char *error_level = level_to_string(level);
    int file_write_status;
    int return_status = OK;
    pthread_mutex_lock(&log_mutex);
    {
        file_write_status = fprintf(
            log_file,
            "%s | %-5s | file: %s | function: %s | line: %d | message: ",
            time_string, error_level, file_name, func, line
        );
        if (file_write_status < 0) {
            return_status = ERROR_WRITE_TO_LOG_FILE;
            goto END_WRITING_TO_LOG;
        }

        file_write_status = vfprintf(log_file, fmt, ap);
        if (file_write_status < 0) {
            return_status = ERROR_WRITE_TO_LOG_FILE;
            goto END_WRITING_TO_LOG;
        }

        file_write_status = fputc('\n', log_file);
        if (file_write_status == EOF) {
            return_status = ERROR_WRITE_TO_LOG_FILE;
            goto END_WRITING_TO_LOG;
        }

        file_write_status = fflush(log_file);
        if (file_write_status == EOF) {
            return_status = ERROR_WRITE_TO_LOG_FILE;
            goto END_WRITING_TO_LOG;
        }

        if (level == ERROR) {
            void *frames[BACKTRACE_FRAMES];
            int nframes = backtrace(frames, BACKTRACE_FRAMES);
            backtrace_symbols_fd(frames, nframes, fileno(log_file));
        }
    }

END_WRITING_TO_LOG:
    pthread_mutex_unlock(&log_mutex);
    va_end(ap);

    return return_status;
}

error_level get_error_level_from_string(const char* str) {
    if (strcmp(str, "INFO") == 0) {
        return INFO;
    }

    if (strcmp(str, "WARN") == 0) {
        return WARN;
    }

    if (strcmp(str, "ERROR") == 0) {
        return ERROR;
    }

    return DEBUG;
}

void logger_close(void) {
    pthread_mutex_lock(&log_mutex);
    if (logger != NULL) {
        fclose(logger->log_file);
        free(logger);
        logger = NULL;
    }
    pthread_mutex_unlock(&log_mutex);
}

static const char* level_to_string(const error_level level) {
    switch (level) {
        case INFO: return "INFO";
        case WARN: return "WARN";
        case ERROR: return "ERROR";
        default: return "DEBUG";
    }
}

// алгоритм Говарда Хиннанта
static void civil_from_days(long long z, int *y, unsigned *m, unsigned *d) {
    z += 719468;
    const long long era = (z >= 0 ? z : z - 146096) / 146097;
    const unsigned doe = (unsigned)(z - era * 146097);                      /* [0, 146096] */
    const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    const long long yr = (long long)yoe + era * 400;
    const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);           /* [0, 365] */
    const unsigned mp  = (5 * doy + 2) / 153;                               /* [0, 11] */
    *d = (int)(doy - (153 * mp + 2) / 5 + 1);                               /* [1, 31] */
    *m = mp + (mp < 10 ? 3 : -9);                                           /* [1, 12] */
    *y = (int)(yr + (*m <= 2));
}

// алгоритм Говарда Хиннанта
static void format_time_utc(const struct timespec *ts, char *out, const size_t n) {
    const long long secs = (long long)ts->tv_sec;
    long long days = secs / 86400;
    long long rem  = secs % 86400;
    if (rem < 0) { rem += 86400; days -= 1; }        /* корректно для дат до 1970 */

    int y;
    unsigned m, d;
    civil_from_days(days, &y, &m, &d);
    snprintf(
        out, n, "%04d-%02u-%02u %02u:%02u:%02u.%03ld",
        y, m, d,
        (unsigned)(rem / 3600), (unsigned)(rem % 3600 / 60), (unsigned)(rem % 60),
        ts->tv_nsec / 1000000L
    );
}

int check_error_level(const char* level) {
    if (level == NULL) {
        return -1;
    }

    if (
        strcmp(level, "DEBUG") == 0
        || strcmp(level, "INFO") == 0
        || strcmp(level, "WARN") == 0
        || strcmp(level, "ERROR") == 0)
    {
        return 0;
    }

    return -1;
}
