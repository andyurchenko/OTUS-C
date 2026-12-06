#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include "logger/edu_logger.h"
#include <unistd.h>

static const int FILE_NAME = 1;
static const int ERROR_LEVEL = 2;


static void * thread_routine_log_error(void *arg) {
    char *thread_name = (char *) arg;
    for (int i = 0; i < 10; i++) {
        log_error("%s has logged[%d]", thread_name, i);
        sleep(1);
    }
    return NULL;
}

static void * thread_routine_log_info(void *arg) {
    char *thread_name = (char *) arg;
    for (int i = 0; i < 10; i++) {
        log_info("%s has logged[%d]", thread_name, i);
        sleep(1);
    }
    return NULL;
}

static void * thread_routine_log_warn(void *arg) {
    char *thread_name = (char *) arg;
    for (int i = 0; i < 10; i++) {
        log_warn("%s has logged[%d]", thread_name, i);
        sleep(1);
    }
    return NULL;
}

int main(const int argc, const char *argv[]) {
    if (argc != 3) {
        fprintf(stderr,"Usage: file_name, error_level\n");
        return EXIT_FAILURE;
    }


    const int init_status = logger_init(argv[FILE_NAME], argv[ERROR_LEVEL]);
    if (init_status != OK) {
        switch (init_status) {
            case ERROR_LOG_FILE_OPEN_OR_CREATE: fprintf(stderr, "Error opening log file\n"); break;
            case ERROR_MEM_ALLOC_LOGGER_FAILED: fprintf(stderr, "Error allocating memory for a looger\n"); break;
            default: fprintf(stderr, "Unknow error when initiating a logger.\n");
        }
        return EXIT_FAILURE;
    }

    pthread_t thread_1, thread_2, thread_3;

    if (pthread_create(&thread_1, NULL, &thread_routine_log_error, "thread_1") != 0) {
        perror("pthread_create thread_1");
        exit(1);
    }

    if (pthread_create(&thread_2, NULL, &thread_routine_log_info, "thread_2") != 0) {
        perror("pthread_create thread_2");
        exit(1);
    }

    if (pthread_create(&thread_3, NULL, &thread_routine_log_warn, "thread_3") != 0) {
        perror("pthread_create thread_3");
        exit(1);
    }

    pthread_join(thread_1, NULL);
    pthread_join(thread_2, NULL);
    pthread_join(thread_3, NULL);

    logger_close();

    return EXIT_SUCCESS;
}

