## Architecture Overview ##

### System Summary ###

This project implements a cooperative task scheduler on the ATmega328P by using a 1ms hardware timer as a time base.

This system has three important layers that interact with each other.

- Timer layer (hardware timer base)
- Scheduler layer (task execution logic)
- Application layer (user-defined tasks)

This design seperates interrupt-driven timekeeping from task execution to maintain deterministic behavior and ISE minimalism

---

### High-Level Architecture ###

Application Task <-- Scheduler <-- Timer1 ISR (1ms)

---

### 3. Module Responsibilites ###

#### timer.c ####

- Configures Timer1 into CTC mode
- Generates 1ms periodic interrupt
- Increments global system tick

Constraints:
ISR is short and deterministic

Example:

ISR(TIMER1_COMPA_vect) {
    systemTick++;
}

---
#### scheduler.c ####

Defines task structure:

typedef struct {
    uint32_t period;
    uint32_t lastRun;
    void (*taskFunc) (void);
} Task;

Scheduler logic:

1. Reads current tick atomically
2. Iterates through task table
3. Execute tasks whose period has elapsed

Condition:

if ((now - lastRun) >= period)

Time complexity: O(n)

---

#### main.c ####

- Intializes hardware 
- Registers tasks
- Calls scheduler_run() inside main loop

While (1) {
    scheduler_run();
}

Task must:
- Be non-blocking
- Return as quickly as possible
- Avoid delay loops

---

### Concurrency Model ###

The system has two execution contexts:

1. Interrupt context (TIMER1 ISR)
2. Main loop context (Scheduler + Tasks)

Shared Data:
systemTick (modified ISR, read in main)

Since our MCU is an 8-bit, reading 32-bit variable is not atomic.
Atomic protection is implemented using cli()/sei() when accessing systemTick

---

### Design Decisions ###

#### Why Cooperative? ####

- Low RAM usage
- Minimal overhead
- Easy to reason about
- Suitable for smaller systems

#### Why 32-bit tick? ####

- Allows long uptime
- Avoids frequent overflows
- Simplifies scheduling logic

#### Why No Blokcing Delays? ####

- We want to keep out system as responsive as much as we possibly can, All timing must be tick driven

