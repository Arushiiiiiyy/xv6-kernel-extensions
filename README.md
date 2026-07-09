# xv6 Kernel Extensions

This repository contains a set of xv6-riscv kernel extensions and the user-space tests used to exercise them.

## What is included

- `getreadcount()` syscall to track the total number of bytes read by the kernel.
- `waitx()` syscall to return a child process's runtime and wait time.
- Scheduler support for:
  - the default round-robin scheduler
  - FCFS scheduling when built with `SCHEDULER=FCFS`
  - CFS-style scheduling when built with `SCHEDULER=CFS`
- User programs:
  - `readcount` to verify the read-count syscall
  - `schedulertest` to print runtime and wait-time statistics

## Files

- `xv6_modifications.patch` - patch against xv6-riscv containing the kernel and user-space changes
- `readcount.c` - standalone copy of the read-count test program
- `report.pdf` - project report / explanation of the changes

## How to use

These changes are meant to be applied to a working xv6-riscv checkout.

1. Clone or open the upstream xv6-riscv repository.
2. Apply the patch:

   ```bash
   git apply xv6_modifications.patch
   ```

3. Build and run xv6 using the normal xv6 make targets:

   ```bash
   make qemu
   ```

   To try the alternate schedulers, build with:

   ```bash
   make SCHEDULER=FCFS qemu
   make SCHEDULER=CFS qemu
   ```

## Tests

- Run `readcount` inside xv6 to confirm the read counter increases after reading a file.
- Run `schedulertest` to create several CPU-bound children and print runtime/wait-time results from `waitx()`.

## Notes

- The patch updates `Makefile`, kernel syscall plumbing, process accounting, and scheduler logic.
- The code is based on the MIT xv6-riscv tree, with local extensions layered on top.
