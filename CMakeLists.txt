cmake_minimum_required(VERSION 3.16)

project(OSSimulator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wpedantic)

add_executable(os_simulator
    src/main.cpp
    src/core/Clock.cpp
    src/core/Event.cpp
    src/core/SimulatorEngine.cpp
    src/core/Telemetry.cpp
    src/subsystems/hardware/InterruptSystem.cpp
    src/subsystems/hardware/Hardware.cpp
    src/subsystems/scheduler/Scheduler.cpp
    src/subsystems/deadlock/BankersAlgorithm.cpp
    src/subsystems/vmem_io/DiskScheduling.cpp
    src/subsystems/memory/Memory.cpp
    src/subsystems/sync/Synchronization.cpp
    src/subsystems/process/Process.cpp
    src/subsystems/threads/Thread.cpp
)

target_include_directories(os_simulator PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
find_package(Threads REQUIRED)
target_link_libraries(os_simulator PRIVATE Threads::Threads)

enable_testing()
add_executable(core_smoke_test tests/core_smoke_test.cpp
    src/core/Clock.cpp
    src/core/Event.cpp
)
target_include_directories(core_smoke_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(core_smoke_test PRIVATE Threads::Threads)
add_test(NAME core_smoke_test COMMAND core_smoke_test)

add_executable(hardware_smoke_test tests/hardware_smoke_test.cpp
    src/core/Clock.cpp
    src/core/Event.cpp
    src/core/SimulatorEngine.cpp
    src/core/Telemetry.cpp
    src/subsystems/hardware/InterruptSystem.cpp
    src/subsystems/hardware/Hardware.cpp
    src/subsystems/scheduler/Scheduler.cpp
    src/subsystems/deadlock/BankersAlgorithm.cpp
    src/subsystems/vmem_io/DiskScheduling.cpp
    src/subsystems/memory/Memory.cpp
    src/subsystems/sync/Synchronization.cpp
    src/subsystems/process/Process.cpp
    src/subsystems/threads/Thread.cpp
)
target_include_directories(hardware_smoke_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(hardware_smoke_test PRIVATE Threads::Threads)
add_test(NAME hardware_smoke_test COMMAND hardware_smoke_test)

add_executable(algorithm_smoke_test tests/algorithm_smoke_test.cpp
    src/subsystems/scheduler/Scheduler.cpp
    src/subsystems/deadlock/BankersAlgorithm.cpp
    src/subsystems/vmem_io/DiskScheduling.cpp
    src/subsystems/memory/Memory.cpp
    src/subsystems/sync/Synchronization.cpp
    src/subsystems/process/Process.cpp
    src/subsystems/threads/Thread.cpp
)
target_include_directories(algorithm_smoke_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(algorithm_smoke_test PRIVATE Threads::Threads)
add_test(NAME algorithm_smoke_test COMMAND algorithm_smoke_test)
