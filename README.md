# AVR Cooperative Scheduler (Bare-Metal)

## Overview

This project implements a cooperative task scheduler on the ATmega328P using 1ms hardware timer interrupts.The design avoids blocking delays and follows embedded best practices suitable for resource-constrained 8-bit microcontrollers.

Target MCU: ATmega328P @ 16MHz
Toolchain: avr-gcc (no arduino framework)

---

## Features
- 1ms hardware timer interupt (CTC)
- 32-bit system tick
- Overflow scheduling
- Atomic tick access
- O(n) cooperative scheduler
- Modular structure
- No blocking delays

---

## Architecture
This system id divided into three layers

### 1. Timer Layer
- Configures Timer1 in CTC mode
- Generates a 1ms interrupt
- Increments global system tick

### 2. Scheduler Layer
- Maintains task table
- Executes tasks based on period
- Uses overflow-safe subtraction

### 3. Application Layer
- Implements tasks (LED blink, button handling, status reporting)
- All tasks must be non-blocking
- Task must return quickly to maintain responsiveness

---

## Timing model
- 1 tick frequency @ 1ms
- Tick type: uint32_t
- Why?
    - Maximum rollerover period of roughly ~49.7 days

---


## Build Instructions

### Requirements
- avr-gcc
- avr-objcopy
- avrdude

### Build
- make
In which generates schduler.elf and scheduler.hex

### Flash
- make flash

---

## Target Hardware
ATmega328p @ 16MHz

## Design Decisions
- Low overhead
- Deterministic execution
- Simplicity
- Small RAM footprint