#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdint.h>

typedef void (*TaskFunction) (void);

typedef struct {
    uint32_t period;
    uint32_t lastRun;
    TaskFunction taskFunc;
} Task;

void scheduler_init(Task* taskList, uint8_t numTasks);
void scheduler_run(void);

#endif