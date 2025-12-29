/*
 * Replace the following string of 0s with your student number
 * 22014875
 */
#include "ipc_jobqueue.h"
#include <errno.h>
/* 
 * DO NOT EDIT the ipc_jobqueue_new function.
 */
ipc_jobqueue_t* ipc_jobqueue_new(proc_t* proc) {
    ipc_jobqueue_t* ijq = ipc_new(proc, "ipc_jobq", sizeof(pri_jobqueue_t));
    
    if (!ijq) 
        return NULL;
    
    if (proc->is_init)
        pri_jobqueue_init((pri_jobqueue_t*) ijq->addr);
    
    return ijq;
}

job_t* ipc_jobqueue_dequeue(ipc_jobqueue_t* ijq, job_t* dst) {
    if (!ijq) {
        return pri_jobqueue_dequeue(NULL, dst);
    }

    do_critical_work(ijq->proc);

    return pri_jobqueue_dequeue((pri_jobqueue_t*) ijq->addr, dst);
}

void ipc_jobqueue_enqueue(ipc_jobqueue_t* ijq, job_t* job) {
    if (!ijq) {
        return pri_jobqueue_enqueue(NULL, job);
    }

    do_critical_work(ijq->proc);

    return pri_jobqueue_enqueue((pri_jobqueue_t*) ijq->addr, job);
}

bool ipc_jobqueue_is_empty(ipc_jobqueue_t* ijq) {
    if (!ijq) {
        return pri_jobqueue_is_empty(NULL);
    }

    do_critical_work(ijq->proc);

    return pri_jobqueue_is_empty((pri_jobqueue_t*) ijq->addr);
}


bool ipc_jobqueue_is_full(ipc_jobqueue_t* ijq) {
    if (!ijq) {
        return pri_jobqueue_is_full(NULL);
    }

    do_critical_work(ijq->proc);

    return pri_jobqueue_is_full((pri_jobqueue_t*) ijq->addr);
}

job_t* ipc_jobqueue_peek(ipc_jobqueue_t* ijq, job_t* dst) {
    if (!ijq) {
        return pri_jobqueue_peek(NULL, dst);
    }

    do_critical_work(ijq->proc);

    return pri_jobqueue_peek((pri_jobqueue_t*) ijq->addr, dst);
}


int ipc_jobqueue_size(ipc_jobqueue_t* ijq) {
    if (!ijq) {
        return pri_jobqueue_size(NULL);
    }

    do_critical_work(ijq->proc);

    return pri_jobqueue_size((pri_jobqueue_t*) ijq->addr);
}

int ipc_jobqueue_space(ipc_jobqueue_t* ijq) {
    if (!ijq) {
        return pri_jobqueue_space(NULL);
    }

    do_critical_work(ijq->proc);

    return pri_jobqueue_space((pri_jobqueue_t*) ijq->addr);
}

void ipc_jobqueue_delete(ipc_jobqueue_t* ijq) {
    if (!ijq || !ijq->proc) {
        return;
    }

    if (ijq->proc->is_init && ijq->addr) {
        pri_jobqueue_delete((pri_jobqueue_t*) ijq->addr);
    }

    ipc_delete(ijq);
}
