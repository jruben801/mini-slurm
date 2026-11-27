#include <stdio.h>
#include "scheduler.h"
#include "logger.h"

void schedule_job(const Job *job)
{
    log_info("Scheduler initialized");
    printf("Scheduling job %d\n", job->id);
    printf("Priority: %d\n", job->priority);
    printf("CPUs required: %d\n", job->cpu_required);
}



