# Timing Analysis #

## 1. Time Configurations ##

MCU clock: 16MHz
Timer1 Prescaler: 64

Time frequency after prescaler:
16,000,000/64 = 250,000 Hz

Therefore:
OCR1A = 249

This produces a 1ms periodic interrupt

---

## 2. System Tick ##

Tick Resolution: 1ms
Tick Type: uint32_t 

Max Tick Value:
2^32 - 1

Max Uptime before overflow:
~49.7 days

Overflow-safe scheduling is implemented using unsigned subtraction:

if ((now - lastRun) >= period)

Ensures correct behavior even after rollover

---

## 3.  Worst-Case Execution Considerations ##

ISR execution:

- Only increments systemTick
- Minimal execution time

Scheduler execution:

- Iterates over task table O(n)
- Execution time scales lineraly with task count

System Responsiveness deponds on:

- Number of tasks
- Task execution time
- ISR frequency

---

## 4. Jitter Considerations ##

Tasks start time may jiter due to:

- Other task execution time
- Scheduler loop duration
- Interrupt latency

Because scheduling is cooperative, long-running tasks increase latency and jitter

---

## 5. Practical Limits ##

- Minimal task period: 1ms (tick-resolution)
- Max reliable period: limited by 32-bit counter
- Task execution must be shorter than smallest scheduling interval

System performance is suitable for:

- LED control
- Periodic sensor polling
- Basic state machines
- Low-frequency control systems

