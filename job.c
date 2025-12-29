/*
 * Replace the following string of 0s with your student number
 * 22014875
 */
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <assert.h>
#include "job.h"

#include "test/munit/munit.h"
#include "test/munit/munit.h"

/* 
 * DO NOT EDIT the job_new function.
 */
job_t* job_new(pid_t pid, unsigned int id, unsigned int priority, 
    const char* label) {
    return job_set((job_t*) malloc(sizeof(job_t)), pid, id, priority, label);
}

job_t* job_copy(job_t* src, job_t* dst) {
    // return null if src is NULL, and set errno to invalid argument
    if (src == NULL) {
        errno = EINVAL;
        return NULL;
    }

    // return null if src label is not of length MAX_NAME_SIZE-1, and set errno to invalid argument
    if (strlen(src->label) != MAX_NAME_SIZE-1) {
        errno = EINVAL;
        return NULL;
    }

    // if src and dst are identical, return dst pointer
    if (job_is_equal(src, dst)) {
        return dst;
    }

    // if dst NULL allocates a new job. If null after, set errno to no memory, return NULL.
    if (dst == NULL) {
        dst = (job_t*) malloc(sizeof(job_t));
        if (dst == NULL) {
            errno = ENOMEM;
            return NULL;
        }
    }

    // Copy src to dst and return it
    dst->pid = src->pid;
    dst->id = src->id;
    dst->priority = src->priority;
    strncpy(dst->label, src->label, MAX_NAME_SIZE-1);
    return dst;
}


void job_init(job_t* job) {
    //If job is NULL do nothing
    if (job == NULL) {
        return;
    }

    //Set pid, id and priority to 0, set label to the pad_string
    job->pid = 0;
    job->id = 0;
    job->priority=0;
    strncpy(job->label, PAD_STRING, MAX_NAME_SIZE);
}


bool job_is_equal(job_t* j1, job_t* j2) {
    // Return true if both jobs NULL
    if (j1 == NULL && j2 == NULL) {
        return true;
    }

    // Return false if one job NULL and other is not
    if (j1 == NULL || j2 == NULL) {
        return false;
    }

    //returns true if strings are equal, false if not
    return (j1->pid == j2->pid && j1->id == j2->id && j1->priority == j2->priority && strcmp(j1->label, j2->label) == 0);

}

job_t* job_set(job_t* job, pid_t pid, unsigned int id, unsigned int priority,
    const char* label) {

    // if job is null, return null pointer
    if (job == NULL) {
        return NULL;
    }
    if (label == NULL) {
        label = PAD_STRING;
    }

    // if job already has the given parameters, return the job as is.
    if (job->pid == pid && job->id == id && job->priority == priority && strcmp(job->label, label) == 0) {
        return job;
    }

    char formatted_label[MAX_NAME_SIZE];
    int label_length = strlen(label);

    strncpy(formatted_label, label, MAX_NAME_SIZE - 1);

    if (label_length < MAX_NAME_SIZE - 1) {
        memset(formatted_label + label_length, '*', MAX_NAME_SIZE - 1 - label_length);
    }

    formatted_label[MAX_NAME_SIZE - 1] = '\0';


    //set the jobs pid, id, priority, and label then return job
    job->pid = pid;
    job->id = id;
    job-> priority = priority;
    strncpy(job->label, formatted_label, MAX_NAME_SIZE);
    return job;
}

char* job_to_str(job_t* job, char* str) {
    if (job == NULL) {
        return NULL;
    }

    if (strlen(job->label) != MAX_NAME_SIZE-1) {
        return NULL;
    }

    if (str == NULL) {
        str = (char*) malloc(JOB_STR_SIZE);
        if (str == NULL) {
            errno = ENOMEM;
            return NULL;
        }
    }

    snprintf(str, JOB_STR_SIZE, JOB_STR_FMT, job->pid, job->id, job->priority, job->label);

    return str;
}

job_t* str_to_job(char* str, job_t* job) {
    if (str == NULL || strlen(str) != JOB_STR_SIZE -1) {
        return NULL;
    }

    pid_t pid;
    unsigned int id, priority;
    char label[MAX_NAME_SIZE-1];

    int parsed = sscanf(str, JOB_STR_FMT, &pid, &id, &priority, label);
    if (parsed != 4) {
        return NULL;
    }

    if (strlen(label) != MAX_NAME_SIZE-1) {
        return NULL;
    }

    if (job == NULL) {
        job = (job_t*) malloc(sizeof(job_t));
        if (job == NULL) {
            return NULL;
        }
    }

    char formatted_label[MAX_NAME_SIZE];
    int label_length = strlen(label);

    strncpy(formatted_label, label, MAX_NAME_SIZE - 1);

    if (label_length < MAX_NAME_SIZE - 1) {
        memset(formatted_label + label_length, '*', MAX_NAME_SIZE - 1 - label_length);
    }

    formatted_label[MAX_NAME_SIZE - 1] = '\0';

    job->pid = pid;
    job->id = id;
    job->priority = priority;
    strncpy(job->label, formatted_label, MAX_NAME_SIZE);

    return job;
}


void job_delete(job_t* job) {

    if (job == NULL) {
        return;
    }

    free(job);
}

