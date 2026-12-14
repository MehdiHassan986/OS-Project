#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>
#include <memory>

namespace ossim {

enum class ProcessState : std::uint8_t { NEW, READY, RUNNING, WAITING, TERMINATED };
enum class ExecutionMode : std::uint8_t { USER, KERNEL };

struct RegisterContext {
    std::uint64_t programCounter{0};
    std::uint64_t stackPointer{0};
    std::uint64_t framePointer{0};
    std::vector<std::uint64_t> generalRegisters;
};

struct PCB {
    std::int64_t pid{-1};
    std::optional<std::int64_t> ppid;
    std::string name;
    ProcessState state{ProcessState::NEW};
    ExecutionMode mode{ExecutionMode::USER};

    RegisterContext context;
    std::uint64_t pc{0};
    int priority{0};
    std::uint64_t arrivalTime{0};
    std::uint64_t burstTime{0};
    std::uint64_t remainingTime{0};
    std::uint64_t completionTime{0};
    std::uint64_t responseTime{0};
    std::uint64_t turnaroundTime{0};
    std::uint64_t waitingTime{0};
    bool hasStarted{false};

    std::uint64_t memoryBase{0};
    std::uint64_t memoryLimit{0};
    std::uint64_t cpuTime{0};
    std::uint64_t ioTime{0};
    std::uint64_t contextSwitches{0};
    double predictedBurst{0.0};

    std::vector<std::shared_ptr<PCB>> children;
};

} // namespace ossim
