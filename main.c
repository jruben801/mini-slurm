#include "scheduler.h"

int main(void)
{
    Job job = {
        .id = 1001, 
        .priority = 5,
        .cpu_required = 2
    };

    schedule_job(&job);

    return 0;
}
