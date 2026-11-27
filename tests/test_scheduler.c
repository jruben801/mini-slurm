#include <stdio.h>
#include <assert.h>
#include "scheduler.h"

static void test_pending_to_running(void)
{
    // Arrange
    Job job = {
        .id = 1001,
        .priority = 5,
        .cpu_required = 2,
        .state = JOB_PENDING
    };

    // Act
    bool result = job_transition(&job, JOB_RUNNING);

    // Assert
    assert(result == true);
    assert(job.state == JOB_RUNNING);

    printf("[PASS] TC-001: Pending to Running\n");
}

static void test_running_to_completed(void)
{
    // Arrange
    Job job = {
        .id = 1001,
        .priority = 5,
        .cpu_required = 2,
        .state = JOB_RUNNING
    };

    // Act
    bool result = job_transition(&job, JOB_COMPLETED);

    // Assert
    assert(result == true);
    assert(job.state == JOB_COMPLETED);

    printf("[PASS] TC-002: Running to Complete\n");
}

static void test_running_to_failed(void)
{
    // Arrange
    Job job = {
        .id = 1001,
        .priority = 5,
        .cpu_required = 2,
        .state = JOB_RUNNING
    };

    // Act
    bool result = job_transition(&job, JOB_FAILED);

    // Assert
    assert(result == true);
    assert(job.state == JOB_FAILED);

    printf("[PASS] TC-003: Running to Failed\n");
}

static void test_pending_to_complete(void)
{
    // Arrange
    Job job = {
        .id = 1001,
        .priority = 5,
        .cpu_required = 2,
        .state = JOB_PENDING
    };

    // Act
    bool result = job_transition(&job, JOB_COMPLETED);

    // Assert
    assert(result == false);
    assert(job.state == JOB_PENDING);

    printf("[PASS] TC-004: Pending to Complete\n");
}

static void test_completed_to_running(void)
{
    // Arrange
    Job job = {
        .id = 1001,
        .priority = 5,
        .cpu_required = 2,
        .state = JOB_COMPLETED
    };

    // Act
    bool result = job_transition(&job, JOB_RUNNING);

    // Assert
    assert(result == false);
    assert(job.state == JOB_COMPLETED);

    printf("[PASS] TC-005: Completed to Running\n");
}

static void test_failed_to_pending(void)
{
    // Arrange
    Job job = {
        .id = 1001,
        .priority = 5,
        .cpu_required = 2,
        .state = JOB_FAILED
    };

    // Act
    bool result = job_transition(&job, JOB_PENDING);

    // Assert
    assert(result == false);
    assert(job.state == JOB_FAILED);

    printf("[PASS] TC-006: Failed to Pending\n");
}

static void test_running_to_running(void)
{
    // Arrange
    Job job = {
        .id = 1001,
        .priority = 5,
        .cpu_required = 2,
        .state = JOB_RUNNING
    };

    // Act
    bool result = job_transition(&job, JOB_RUNNING);

    // Assert
    assert(result == false);
    assert(job.state == JOB_RUNNING);

    printf("[PASS] TC-007: Running to Running\n");
}

static void test_nullptr_to_running(void)
{
    // Act
    bool result = job_transition(NULL, JOB_RUNNING);

    // Assert
    assert(result == false);

    printf("[PASS] TC-008: NULL Pointer to Running\n");
}

static void test_pending_to_invalid_enum(void)
{
    // Arrange
    Job job = {
        .id = 1001,
        .priority = 5,
        .cpu_required = 2,
        .state = JOB_PENDING
    };

    // Act
    bool result = job_transition(&job, (JobState)10);

    // Assert
    assert(result == false);
    assert(job.state == JOB_PENDING);

    printf("[PASS] TC-009: Pending to Invalid Enum\n");
}

static void test_invalid_enum_to_running(void)
{
    // Arrange
    Job job = {
        .id = 1001,
        .priority = 5,
        .cpu_required = 2,
        .state = (JobState)10
    };

    // Act
    bool result = job_transition(&job, JOB_RUNNING);

    // Assert
    assert(result == false);
    assert(job.state == (JobState)10);

    printf("[PASS] TC-010: Invalid Enum to Running\n");
}

int main(void)
{
    test_pending_to_running();
    test_running_to_completed();
    test_running_to_failed();
    test_pending_to_complete();
    test_completed_to_running();
    test_failed_to_pending();
    test_running_to_running();
    test_nullptr_to_running();
    test_pending_to_invalid_enum();
    test_invalid_enum_to_running();

    printf("All tests passed!\n");

    return 0;
}
