# Operating System for Raspberry Pi

## Overview

This project is an implementation of a simple, educational operating system in C and ARM assembly, designed to run on a QEMU-simulated Raspberry Pi 2B. It was developed to explore and implement core operating system concepts from the ground up, focusing on low-level programming and hardware interaction.

The OS features a preemptive scheduler, threading, virtual memory management using an MMU, and a basic system call interface.

## Key Features

- **Preemptive Multitasking**: A timer-based preemptive scheduler allows multiple threads to run concurrently.
- **Thread Management**: The kernel can create, manage, and switch between multiple threads of execution.
- **Virtual Memory**: Implements virtual memory using the ARM MMU, providing memory protection and separate address spaces for different processes.
- **Address Space Management**: Each process runs in its own address space, with the kernel managing the allocation and switching of these spaces.
- **System Calls**: A basic set of system calls allows user-space programs to request services from the kernel, such as creating new threads, performing I/O, or sleeping.
- **Interrupt Handling**: A complete interrupt handling mechanism for exceptions, IRQs, and software interrupts (SVC).
- **Hardware Drivers**: Low-level drivers for Raspberry Pi peripherals, including UART for serial communication, a system timer for scheduling, and GPIO for controlling LEDs.

## Project Structure

The project is organized into the following directories:

- `arch/`: Contains architecture-specific code for the ARM CPU and the Raspberry Pi board (BSP).
  - `bsp/`: Board Support Package, including drivers for hardware components.
  - `cpu/`: CPU-specific code, such as the entry point (`entry.S`), interrupt handling, and register definitions.
- `include/`: Header files that mirror the source code structure.
- `kernel/`: The core of the operating system, including the scheduler, thread manager, and kernel startup code.
- `lib/`: A small standard library implementation for functions like `kprintf`, `memcpy`, and `memset`.
- `user/`: User-space applications and the system call interface.
- `test/`: Contains test code, primarily for verifying register state during context switches.
- `toolchain/`: Includes a Makefile and patches for building the necessary cross-compilation toolchain (GCC, QEMU, GDB).
- `Makefile`: The main makefile for building the entire project.
- `kernel.lds`: The linker script that defines the memory layout for the kernel and user programs.

## Building and Running

### 1. Setting up the Toolchain

Before building the OS, you need to set up the cross-compilation toolchain. The necessary tools (GCC, QEMU, GDB) can be built by following the instructions in `toolchain/README.md`.

```sh
cd toolchain
make all
```

Ensure the toolchain's `bin` directory is in your `PATH`.

### 2. Building the Operating System

To build the kernel and user applications, run `make` from the project root:

```sh
make
```

This will create the `build/` directory containing the final kernel image (`kernel.elf`, `kernel.img`).

### 3. Running in QEMU

You can run the operating system in QEMU with the following command:

```sh
make qemu
```

To run with GDB support for debugging:

```sh
# In one terminal
make qemu_debug

# In another terminal
make gdb
```

### 4. Cleaning Up

To remove all generated build files:

```sh
make clean
```
