/*
 * Replace the following string of 0s with your student number
 * 22014875
 */
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>
#include <string.h>
#include "joblog.h"

/* 
 * DO NOT EDIT the new_log_name function. It is a private helper 
 * function provided for you to create a log name from a process 
 * descriptor for use when reading, writing and deleting a log file.
 * 
 * You must work out what the function does in order to use it properly
 * and to clean up after use.
 */
static char* new_log_name(proc_t* proc) {
    static char* joblog_name_fmt = "%s/%.31s%07d.txt";
                                // string format for the name of a log file
                                // declared static to have only one instance

    if (!proc)
        return NULL;

    char* log_name;
            
    asprintf(&log_name, joblog_name_fmt, JOBLOG_PATH, proc->type_label,
        proc->id);

    return log_name;
}

/* 
 * DO NOT EDIT the joblog_init function that sets up the log directory 
 * if it does not already exist.
 */
int joblog_init(proc_t* proc) {
    if (!proc) {
        errno = EINVAL;
        return -1;
    }
        
    int r = 0;
    if (proc->is_init) {
        struct stat sb;
    
        if (stat(JOBLOG_PATH, &sb) != 0) {
            errno = 0;
            r = mkdir(JOBLOG_PATH, 0777);
        }  else if (!S_ISDIR(sb.st_mode)) {
            unlink(JOBLOG_PATH);
            errno = 0;
            r = mkdir(JOBLOG_PATH, 0777);
        }
    }

    joblog_delete(proc);    // in case log exists for proc
    
    return r;
}



job_t* joblog_read(proc_t* proc, int entry_num, job_t* job) {
    int starting_errno = errno;
    errno = 0;

    if (entry_num < 0) {

        errno = starting_errno;
        return NULL;
    }

    if (proc == NULL) {
        errno = starting_errno;
        return NULL;
    }

    char* log_name = new_log_name(proc);

    if (log_name == NULL) {
        errno = starting_errno;
        return NULL;
    }

    FILE* log_file = fopen(log_name, "r");
    free(log_name);
    if (log_file == NULL) {
        errno = starting_errno;
        return NULL;
    }

    char line[JOB_STR_SIZE];
    int current_line = 0;

    while (fgets(line, JOB_STR_SIZE, log_file)) {
        if (current_line == entry_num) {
            if (job == NULL) {
                job = (job_t*) malloc(sizeof(job_t));
                if (job == NULL) {
                    errno = starting_errno;
                    return NULL;
                }
            }

            if (str_to_job(line, job) == NULL) {
                errno = starting_errno;
                return NULL;
            }
            return job;
        }
        current_line++;
    }

    fclose(log_file);
    errno = starting_errno;
    return NULL;

}

void joblog_write(proc_t* proc, job_t* job) {
    int starting_errno = errno;
    errno = 0;

    if (proc == NULL || job == NULL) {
        errno = starting_errno;
        return;
    }

    char* log_name = new_log_name(proc);
    if (log_name == NULL) {
        errno = starting_errno;
        return;
    }

    FILE* log_file = fopen(log_name, "a");
    free(log_name);
    if (log_file == NULL) {
        errno = starting_errno;
        return;
    }

    char job_string[JOB_STR_SIZE];
    job_to_str(job, job_string);

    size_t len = strlen(job_string);
    if (len > 0 && job_string[len - 1] == '\n') {
        job_string[len - 1] = '\0';
    }

    if (fprintf(log_file, "%s\n", job_string) < 0) {
        fclose(log_file);
        errno = starting_errno;
        return;
    }

    fclose(log_file);
    errno = starting_errno;
}

void joblog_delete(proc_t* proc) {
    int starting_ernno = errno;
    errno = 0;

    if (proc == NULL) {
        errno = starting_ernno;
    }

    char* log_name = new_log_name(proc);
    if (log_name == NULL) {
        errno = starting_ernno;
        return;
    }

    unlink(log_name);
    free(log_name);
    errno = starting_ernno;
}