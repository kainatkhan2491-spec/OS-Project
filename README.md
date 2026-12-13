# xv6-RISC-V Operating System Project

xv6 is a re-implementation of Dennis Ritchie's and Ken Thompson's Unix
Version 6 (v6). xv6 loosely follows the structure and style of v6,
but is implemented for a modern RISC-V multiprocessor using ANSI C.

## ABOUT THIS PROJECT

This repository is based on the MIT xv6-RISC-V teaching operating system. This project extends the original xv6-RISC-V codebase by adding operating-system management and monitoring features through kernel modifications and user-level programs.

The project is organized into three modules:

- File System Management
- Device Driver Management
- System Call Management

## PROJECT MODULES

### Module 1: File System Management

This module includes the following features:

1. **File Permission Management** — manages file permissions.
2. **File Ownership Management** — manages file ownership information.
3. **File Access History / Audit Logging** — records file-access activity for auditing.

### Module 2: Device Driver Management

This module focuses on device monitoring and performance information:

1. **Device Usage Monitoring** — monitors device operations and usage.
2. **Device Error Tracking** — tracks device errors.
3. **Device Performance Statistics** — collects device performance and timing statistics.

The implementation includes monitoring for the UART console and VirtIO disk.

### Module 3: System Call Management

This module adds system-call monitoring and control features:

1. **System Call Tracing** — displays trace information for selected system calls.
2. **System Call Usage Monitoring** — monitors system-call usage.
3. **System Call Usage Limit** — applies a configurable system-call usage limit to the `sysmanager` program.
4. **System Call Return Status Monitoring** — monitors and displays system-call return status.

## ACKNOWLEDGMENTS

xv6 is inspired by John Lions's Commentary on UNIX 6th Edition (Peer
to Peer Communications; ISBN: 1-57398-013-7; 1st edition (June 14,
2000)). See also https://pdos.csail.mit.edu/6.1810/, which provides
pointers to on-line resources for v6.

The following people have made contributions: Russ Cox (context switching,
locking), Cliff Frey (MP), Xiao Yu (MP), Nickolai Zeldovich, and Austin
Clements.

We are also grateful for the bug reports and patches contributed by
Abhinavpatel00, Takahiro Aoyagi, Marcelo Arroyo, Hirbod Behnam, Silas
Boyd-Wickizer, Anton Burtsev, carlclone, Ian Chen, clivezeng, Dan
Cross, Cody Cutler, Mike CAT, Tej Chajed, Asami Doi,Wenyang Duan,
echtwerner, eyalz800, Nelson Elhage, Saar Ettinger, Alice Ferrazzi,
Nathaniel Filardo, flespark, Peter Froehlich, Yakir Goaron, Shivam
Handa, Matt Harvey, Bryan Henry, jaichenhengjie, Jim Huang, Matúš
Jókay, John Jolly, Alexander Kapshuk, Anders Kaseorg, kehao95,
Wolfgang Keller, Jungwoo Kim, Jonathan Kimmitt, Eddie Kohler, Vadim
Kolontsov, Austin Liew, Bruce Lowekamp, l0stman, Pavan Maddamsetti,
Imbar Marinescu, Yandong Mao, Matan Shabtay, Hitoshi Mitake, Carmi
Merimovich, mes900903, Mark Morrissey, mtasm, Joel Nider, Hayato Ohhashi,
OptimisticSide, papparapa, phosphagos, Harry Porter, Greg Price, Zheng
qhuo, Quancheng, RayAndrew, Jude Rich, segfault, Ayan Shafqat, Eldar
Sehayek, Yongming Shen, Fumiya Shigemitsu, snoire, Taojie, Cam Tenny,
tyfkda, Warren Toomey, Stephen Tu, Alissa Tung, Rafael Ubal, unicornx,
Amane Uehara, Pablo Ventura, Luc Videau, Xi Wang, WaheedHafez, Keiichi
Watanabe, Lucas Wolf, Nicolas Wolovick, wxdao, Grant Wu, x653, Andy
Zhang, Jindong Zhang, Icenowy Zheng, ZhUyU1997, and Zou Chang Wei.

## ERROR REPORTS

Please send errors and suggestions to Frans Kaashoek and Robert Morris
(kaashoek,rtm@mit.edu). The main purpose of xv6 is as a teaching
operating system for MIT's 6.1810, so we are more interested in
simplifications and clarifications than new features.

## BUILDING AND RUNNING XV6

You will need a RISC-V "newlib" tool chain from
https://github.com/riscv/riscv-gnu-toolchain, and qemu compiled for
riscv64-softmmu. Once they are installed, and in your shell
search path, you can run:

```bash
make qemu
```

### Building and Running This Project on Windows

This project is developed and tested on Windows using MSYS2 UCRT64 with the RISC-V cross-compiler and QEMU installed.

Open the MSYS2 UCRT64 terminal and run:

```bash
cd "/d/OS Project/OS-Project"
make qemu
```

To build the kernel and file-system image without starting QEMU:

```bash
make kernel/kernel fs.img
```

To format the source files:

```bash
make fmt
```

## TECHNOLOGIES AND TOOLS

- **Operating System:** xv6-RISC-V
- **Programming Language:** C
- **Architecture:** RISC-V
- **Compiler:** RISC-V GCC
- **Emulator:** QEMU
- **Build Tool:** GNU Make

## REFERENCES

- [MIT xv6-RISC-V source repository](https://github.com/mit-pdos/xv6-riscv)
- [MIT xv6-RISC-V book](https://github.com/mit-pdos/xv6-riscv-book)
- [MIT 6.1810 course resources](https://pdos.csail.mit.edu/6.1810/)
