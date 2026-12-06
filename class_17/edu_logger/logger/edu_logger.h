#ifndef EDU_LOGGER_EDU_LOGGER_H
#define EDU_LOGGER_EDU_LOGGER_H
#include <stdio.h>

typedef enum errors {
    OK,
    ERROR_LOG_FILE_OPEN_OR_CREATE,
    ERROR_LOG_INITIALIZATION_FAILED,
    ERROR_WRITE_TO_LOG_BUF,
    ERROR_WRITE_TO_LOG_FILE,
    ERROR_MEM_ALLOC_LOGGER_FAILED,
    ERROR_LOG_INIT_WRONG_PARAMETER,
    ERROR_LOG_IS_NOT_INITIALIZED,
    ERROR_LOG_USE_WRONG_PARAMETER,
} errors;

typedef enum error_level {
    DEBUG,
    INFO,
    WARN,
    ERROR,
} error_level;

typedef struct error_logger {
    error_level specified_level;
    FILE *log_file;
} error_logger;

int write_log(error_level level, const char* file_name, int line, const char* func, const char *fmt, ...);
int logger_init(const char *file_name, const char *level);
void logger_close(void);

#define log_debug(...) write_log(DEBUG, __FILE__, __LINE__, __func__, __VA_ARGS__)
#define log_info(...) write_log(INFO, __FILE__, __LINE__, __func__, __VA_ARGS__)
#define log_warn(...) write_log(WARN, __FILE__, __LINE__, __func__, __VA_ARGS__)
#define log_error(...) write_log(ERROR, __FILE__, __LINE__, __func__, __VA_ARGS__)

#endif //EDU_LOGGER_EDU_LOGGER_H
