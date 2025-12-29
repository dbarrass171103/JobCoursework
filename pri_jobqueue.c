/*
 * Replace the following string of 0s with your student number
 * 22014875
 */
#include <stdlib.h>
#include <stdbool.h>
#include "pri_jobqueue.h"

pri_jobqueue_t* pri_jobqueue_new() {
    pri_jobqueue_t* pjq = malloc(sizeof(pri_jobqueue_t));

    if (pjq == NULL) {
        return NULL;
    }

    pri_jobqueue_init(pjq);
    return pjq;
}

void pri_jobqueue_init(pri_jobqueue_t* pjq) {
    if (pjq == NULL) {
        abort();
    }

    pjq->buf_size = JOB_BUFFER_SIZE;
    pjq->size = 0;
    for (int i=0; i<JOB_BUFFER_SIZE; i++) {
        job_init(&pjq->jobs[i]);
    }
}

job_t* pri_jobqueue_dequeue(pri_jobqueue_t* pjq, job_t* dst) {
    if (pjq == NULL || pjq->size == 0) {
        return NULL;
    }

    int highest_index = -1;
    for (int i=0; i < pjq->buf_size; i++) {
        if (pjq->jobs[i].priority >= 1) {
            if (highest_index == -1 || pjq->jobs[i].priority < pjq->jobs[highest_index].priority ||
                (pjq->jobs[i].priority == pjq->jobs[highest_index].priority && i < highest_index)) {
                highest_index = i;
            }
        }
    }

    if (highest_index == -1) {
        return NULL;
    }

    job_t* job = &pjq->jobs[highest_index];

    if (dst == NULL) {
        dst = malloc(sizeof(job_t));
        if (dst == NULL) {
            return NULL;
        }
    }

    *dst = *job;

    for (int i = highest_index; i < pjq->buf_size - 1; i++) {
        pjq->jobs[i] = pjq->jobs[i + 1];
    }

    job_init(&pjq->jobs[pjq->buf_size-1]);

    pjq->size--;

    return dst;
}

void pri_jobqueue_enqueue(pri_jobqueue_t* pjq, job_t* job) {
    if (pjq == NULL || job == NULL) {
        return;
    }

    if (job->priority < 1) {
        return;
    }

    if (pjq->size >= pjq->buf_size) {
        return;
    }

    for (int i=0; i < pjq->buf_size; i++) {
        if (pjq->jobs[i].priority == 0) {
            pjq->jobs[i] = *job;
            pjq->size++;
            return;
        }
    }
}

bool pri_jobqueue_is_empty(pri_jobqueue_t* pjq) {

    if (pjq == NULL) {
        return true;
    }

    for (int i=0; i < pjq->buf_size; i++) {
        if (pjq->jobs[i].priority != 0) {
            return false;
        }
    }

    return true;
}


bool pri_jobqueue_is_full(pri_jobqueue_t* pjq) {
    if (pjq == NULL) {
        return true;
    }

    if (pjq->size >= pjq->buf_size) {
        return true;
    }

    return false;
}

job_t* pri_jobqueue_peek(pri_jobqueue_t* pjq, job_t* dst) {
    if (pjq == NULL || pjq->size == 0) {
        return NULL;
    }

    int highest_index = -1;
    for (int i=0; i < pjq->buf_size; i++) {
        if (pjq->jobs[i].priority >= 1) {
            if (highest_index == -1 || pjq->jobs[i].priority < pjq->jobs[highest_index].priority ||
                (pjq->jobs[i].priority == pjq->jobs[highest_index].priority && i < highest_index)) {
                highest_index = i;
                }
        }
    }

    if (highest_index == -1) {
        return NULL;
    }

    job_t* job = &pjq->jobs[highest_index];

    if (dst == NULL) {
        dst = malloc(sizeof(job_t));
        if (dst == NULL) {
            return NULL;
        }
    }

    *dst = *job;

    return dst;
}

int pri_jobqueue_size(pri_jobqueue_t* pjq) {
    if (pjq == NULL) {
        return 0;
    }

    return pjq->size;
}

int pri_jobqueue_space(pri_jobqueue_t* pjq) {
    if (pjq == NULL) {
        return 0;
    }

    return pjq->buf_size - pjq->size;
}

void pri_jobqueue_delete(pri_jobqueue_t* pjq) {
    if (pjq == NULL) {
        return;
    }

    free(pjq);
}
