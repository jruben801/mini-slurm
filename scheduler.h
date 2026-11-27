#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdbool.h> // for boolean 

typedef enum{
    JOB_PENDING     = 0,
    JOB_RUNNING     = 1,
    JOB_COMPLETED   = 2,
    JOB_FAILED      = 3
} JobState;

typedef struct {
    int id;
    int priority;
    int cpu_required;
    JobState state;
} Job;

void schedule_job(Job *job);

//declaring the interface
// Converting the JobState enum into human readable represention.
const char *job_state_to_string(JobState state);

// transition handler 
bool job_transition(Job *job, JobState new_state);

#endif
