#include "scheduler.h"
#include "timer.h"

static Task* tasks;
static uint8_t taskCount;

void scheduler_init(Task* taskList, uint8_t numTasks) {
    tasks = taskList;
    taskCount = numTasks;
}

void scheduler_run(void) {
    uint32_t now = timer_getTicks();
    
    for (uint8_t i = 0; i < taskCount; i++) {
        if ((now - tasks[i].lastRun) >= tasks[i].period) {
            tasks[i].lastRun = now;
            tasks[i].taskFunc();
        }
    }
}