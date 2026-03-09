#include <avr/io.h>
#include "scheduler.h"
#include "timer.h"


#define LED_PIN PB5

void ledTask(void);
void ledTask2(void);

Task taskList[] = {
    {500, 0, ledTask}, {1000, 0, ledTask2}
};

#define NUM_TASKS (sizeof(taskList) / sizeof(Task))

int main(void) {
    DDRB |= (1 << LED_PIN);

    timer1_init();
    scheduler_init(taskList, NUM_TASKS);

    while (1)
    {
        scheduler_run();
    }
}

void ledTask(void) {
    PORTB ^= (1 << LED_PIN);
}

void ledTask2(void) {
    PORTB |= (1 << LED_PIN);
}