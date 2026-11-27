#include <stdio.h>
#include "scheduler.h"
#include "logger.h"

void schedule_job(Job *job) {
    log_info("Scheduler initialized");  // Log scheduler initialization

    // Display the job information and initial state
    printf("Scheduling job %d\n", job->id);
    printf("Priority: %d\n", job->priority);
    printf("CPUs required: %d\n", job->cpu_required);
    printf("Initial State: %s\n", job_state_to_string(job->state));

    job->state = JOB_RUNNING;  // Transition the job to JOB_RUNNING

    printf("State: %s\n", job_state_to_string(job->state));  // Display the updated state

    job->state = JOB_COMPLETED; // Transition the job to JOB_COMPLETED

    printf("Final State: %s\n", job_state_to_string(job->state));   // Display the final state
}

//Implementing the function 
const char *job_state_to_string(JobState state)
{
    switch (state) {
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
