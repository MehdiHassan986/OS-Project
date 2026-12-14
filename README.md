# CSC-301 Operating Systems Simulator

A complete, modular Operating Systems educational simulator developed for the CSC-301 Operating System Theory & Lab course. The project includes an offline browser-based implementation and a C++17 core/build implementation.

The simulator demonstrates CPU scheduling, process and thread management, synchronization, deadlocks, memory management, virtual memory, and disk I/O concepts. File-system topics are intentionally excluded.

## Table of Contents

- [Features](#features)
- [Project Structure](#project-structure)
- [Run the Website Offline](#run-the-website-offline)
- [Website Modules](#website-modules)
- [Custom Inputs and Tables](#custom-inputs-and-tables)
- [C++ Build](#c-build)
- [C++ Run](#c-run)
- [JSON Trace Export](#json-trace-export)
- [Example Scenarios](#example-scenarios)
- [Testing](#testing)
- [Demo Workflow](#demo-workflow)
- [Limitations](#limitations)
- [Course Mapping](#course-mapping)
- [Team and Submission](#team-and-submission)

## Features

### CPU Scheduling

- First-Come, First-Served (FCFS)
- Shortest Job First (SJF), non-preemptive
- Shortest Remaining Time First (SRTF), preemptive
- Priority Scheduling: preemptive and non-preemptive
- Round Robin with configurable quantum
- Multilevel Queue (MLQ)
- Multilevel Feedback Queue (MLFQ)
- Gantt chart, completion time, turnaround time, waiting time, response time and context-switch metrics

### Page Replacement

- FIFO
- Optimal (OPT)
- LRU
- MRU
- CLOCK
- Enhanced CLOCK
- LFU
- MFU
- Random
- Custom frame count, reference string, hit/fault counts and victim trace

### Disk Scheduling

- FCFS
- SSTF
- SCAN
- C-SCAN
- LOOK
- C-LOOK
- Configurable initial head position, cylinder range and UP/DOWN direction
- Seek sequence, total head movement and step-by-step seek table

### Process and Thread Management

- PCB lifecycle states: NEW, READY, RUNNING, WAITING and TERMINATED
- Process creation, fork-style cloning and process hierarchy
- Shared memory, message queue and pipe concepts
- TCB table
- One-to-One, Many-to-One and Many-to-Many thread model demonstrations
- Thread pool and join/cancellation concepts

### Synchronization

- Peterson's Algorithm verification
- Mutex/spinlock concepts
- Counting semaphore concepts
- Producer-consumer bounded buffer
- Readers-writers
- Dining philosophers
- Deadlock-prone and deadlock-free philosopher demonstrations

### Deadlock Management

- Resource Allocation Graph cycle/knot visualization
- Banker's Algorithm
- Safe and unsafe request analysis
- Safe sequence output
- Resource-trajectory region classification
- Victim selection and recovery concepts
- Deadlock-prevention resource-ordering demonstration

### Memory Management

- Base and limit address translation
- Fixed/variable partition allocation concepts
- First-Fit, Best-Fit and Worst-Fit
- Internal and external fragmentation concepts
- Contiguous memory allocation visualization
- Heap allocator: malloc, calloc, realloc and free concepts
- Segmentation and paged segmentation
- TLB hit ratio and swap latency
- PFF-based thrashing detection
- LRU block cache and spool queue

## Project Structure

```text
OS Project/
├── README.md
├── CMakeLists.txt
├── build.bat
├── src/
│   ├── main.cpp
│   ├── core/
│   └── subsystems/
│       ├── hardware/
│       ├── process/
│       ├── threads/
│       ├── scheduler/
│       ├── sync/
│       ├── deadlock/
│       ├── memory/
│       └── vmem_io/
├── web/
│   ├── index.html
│   ├── styles.css
│   ├── course.css
│   ├── app.js
│   ├── course.js
│   ├── course-ui.js
│   └── course-extended.js
├── config/scenarios/
│   ├── 01_cpu_comparison.json
│   ├── 02_bankers_safe_vs_unsafe.json
│   ├── 03_dining_philosophers.json
│   ├── 04_paging_lru_thrashing.json
│   └── 05_disk_scan.json
├── output/
└── tests/
```

Excluded topics: file systems, directories, inodes, FAT, file allocation, free-space management and file-system free-space structures.

## Run the Website Offline

### Option 1: Open Directly

Open:

```text
web/index.html
```

in Chrome, Edge or another modern browser. No internet connection is required.

### Option 2: Local HTTP Server

Run from the project folder:

```bat
cd web
python -m http.server 8080
```

Then open:

```text
http://localhost:8080
```

The local server is optional. No external package or CDN is used.

## Website Modules

Use the left navigation panel to open:

1. Overview
2. CPU Scheduling
3. Memory and Paging
4. Disk Scheduling
5. Banker's Algorithm
6. Synchronization
7. Hardware and OS
8. Process and IPC
9. Threads
10. Memory Allocation
11. RAG and Deadlock

## Custom Inputs and Tables

### CPU Scheduling

Enter process data in the editable table:

| PID | Arrival | Burst | Priority |
|---:|---:|---:|---:|
| 1 | 0 | 8 | 2 |
| 2 | 1 | 4 | 1 |

Select an algorithm and quantum, then press **Run simulation**.

### Page Replacement

Enter:

- Number of frames
- Algorithm
- Reference string, for example `7,0,1,2,0,3,0,4`

Use the reference-string table to add, edit or remove page references.

### Disk Scheduling

Enter:

- Initial head position
- Cylinder range
- Requests
- Algorithm
- Direction for applicable algorithms

The result includes the seek sequence, cylinder movement and seek-distance table.

### Banker's Algorithm

Enter Available, Allocation, Maximum and request values. The result reports whether a request is safe or unsafe and displays the safe sequence.

## C++ Build

The C++ implementation requires CMake and a C++17 compiler.

```bat
build.bat
```

Manual build with MinGW/Ninja:

```bat
"C:\Program Files\CMake\bin\cmake.exe" -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=C:/mingw64/bin/g++.exe -DCMAKE_MAKE_PROGRAM=C:/mingw64/bin/ninja.exe
"C:\Program Files\CMake\bin\cmake.exe" --build build -j
```

The C++ build target is:

```text
build/os_simulator.exe
```

## C++ Run

```bat
build\os_simulator.exe --scenario config/scenarios/01_cpu_comparison.json
```

CLI commands:

- `s` — execute one simulation step
- `r` — run to the configured maximum tick
- `q` — quit

## JSON Trace Export

The browser includes an **Export JSON** button. It exports available telemetry including:

- Gantt slices
- Page-table state
- RAG/deadlock state
- Disk head movement
- Simulation metrics

The default C++ trace location is:

```text
output/trace.json
```

## Example Scenarios

| Scenario | File |
|---|---|
| CPU scheduling comparison | `config/scenarios/01_cpu_comparison.json` |
| Banker's safe and unsafe requests | `config/scenarios/02_bankers_safe_vs_unsafe.json` |
| Dining philosophers | `config/scenarios/03_dining_philosophers.json` |
| Paging and LRU thrashing | `config/scenarios/04_paging_lru_thrashing.json` |
| Disk SCAN scheduling | `config/scenarios/05_disk_scan.json` |

## Testing

Recommended verification:

1. Run each CPU algorithm using identical processes and compare Gantt charts and metrics.
2. Test page replacement with identical reference strings and frame counts.
3. Test disk scheduling with the same head and requests under UP and DOWN directions.
4. Test Banker's Algorithm with a known safe request and a known unsafe request.
5. Test Peterson and bounded-buffer traces.
6. Test memory allocation with insufficient memory and varying partition sizes.

Core C++ smoke tests:

```text
tests/core_smoke_test.cpp
tests/hardware_smoke_test.cpp
tests/algorithm_smoke_test.cpp
```

## Demo Workflow

1. Open the website and start on the overview dashboard.
2. Add a custom process workload and run FCFS, SJF, SRTF and RR.
3. Compare turnaround, waiting and response times.
4. Select a page replacement algorithm and run the reference string.
5. Change frame count and compare page faults.
6. Run disk scheduling algorithms with the same requests.
7. Enter a custom Banker matrix and test one safe and one unsafe request.
8. Demonstrate bounded buffer, readers-writers and dining philosophers.
9. Export JSON trace data.

## Limitations

- The browser implementation uses educational deterministic simulation logic.
- Live POSIX/thread demonstrations may require native C++ execution privileges.
- Windows Application Control may block generated `.exe` files on managed devices.
- The web version does not require CMake, a C++ compiler or internet access.
- File-system structures are intentionally not implemented.

## Course Mapping

| Operating Systems Topic | Simulator Module |
|---|---|
| System structure and hardware | Hardware and OS |
| Process concepts and lifecycle | Process and IPC |
| Threads | Threads |
| CPU scheduling | CPU Scheduling |
| Synchronization | Synchronization |
| Deadlocks | RAG and Banker's Algorithm |
| Main memory | Memory Allocation |
| Paging and segmentation | Memory and Paging |
| Virtual memory | Page Replacement and PFF |
| Disk I/O | Disk Scheduling |
| Cache and spooling | Disk I/O module |

## Team and Submission

Add the following before final submission:

- Student names and roll numbers
- Course code and section
- Instructor name
- Submission date
- University/project logo
- Screenshots
- Test results
- References

## License

This project is created for educational use as part of CSC-301 Operating System Theory & Lab.
