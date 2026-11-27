#include <stdio.h>
#include "scheduler.h"
#include "logger.h"

void schedule_job(Job *job) 
{
    if (job == NULL)
    {
        log_error("Cannot schedule a NULL job");
        return;
    }

    log_info("Scheduler initialized");
    printf("Scheduling job %d\n", job->id);
    printf("Priority: %d\n", job->priority);
    printf("CPUs required: %d\n", job->cpu_required);
    printf("Initial State: %s\n", job_state_to_string(job->state));

    if (!job_transition(job, JOB_RUNNING))
    {
        log_error("Invalid job state transition");
        return;
    }

    printf("State: %s\n", job_state_to_string(job->state));
    
    if (!job_transition(job, JOB_COMPLETED))
    {
        log_error("Invalid job state transition");
        return;
    }

    printf("Final State: %s\n", job_state_to_string(job->state));
}

//Implementing the function 
const char *job_state_to_string(JobState state)
{
    switch (state) 
    {
        case JOB_PENDING:
            return "PENDING";
        case JOB_RUNNING:
            return "RUNNING";
        case JOB_COMPLETED:
            return "COMPLETED";
        case JOB_FAILED:
            return "FAILED";
        default:
            return "UNKNOWN";
    }
}

bool job_transition(Job *job, JobState new_state)
{
    if (job == NULL) 
    {
        return false;
    }

    switch (job->state) 
    {
        case JOB_PENDING:
            if(new_state == JOB_RUNNING)
            {
                job->state = new_state;
                return true;
            }
            else
            {
                return false;
            }
        case JOB_RUNNING:
            if(new_state == JOB_COMPLETED || new_state == JOB_FAILED)
            {
                job->state = new_state;
                return true;
            }
            else
            {
                return false;
            }
        case JOB_COMPLETED:
        case JOB_FAILED:
            return false;
        default:
            return false;
    }
}
