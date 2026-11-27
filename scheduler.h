#ifndef SCHEDULER_H
#define SCHEDULER_H

typedef struct {
    int id;
    int priority;
    int cpu_required;
} Job;

void schedule_job(const Job *job);

#endif
