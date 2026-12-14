#pragma once

#include "core/Clock.hpp"
#include "core/SimulatorEngine.hpp"
#include "subsystems/hardware/InterruptSystem.hpp"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace ossim::hardware {

enum class HardwareMode : std::uint8_t {
    USER_MODE,
    KERNEL_MODE
};

enum class IOMode : std::uint8_t {
    PROGRAMMED_POLLING,
    INTERRUPT_DRIVEN,
    DMA
};

struct CPUCore {
    std::size_t id{};
    bool busy{false};
    HardwareMode mode{HardwareMode::KERNEL_MODE};
};

struct IOTask {
    std::uint64_t id{};
    std::uint64_t startTick{};
    std::uint64_t durationTicks{};
    IOMode mode{IOMode::PROGRAMMED_POLLING};
    bool cpuInvolved{true};
    bool completed{false};
};

class DeviceController {
public:
    DeviceController(std::string name, IOMode mode,
                     std::uint64_t transferLatency);

    void reset();
    std::uint64_t startTransfer(std::uint64_t tick);
    bool poll(std::uint64_t tick);
    [[nodiscard]] std::uint64_t completedTransfers() const noexcept;
    [[nodiscard]] IOMode mode() const noexcept;
    [[nodiscard]] const std::string& name() const noexcept;

private:
    std::string name_;
    IOMode mode_;
    std::uint64_t transferLatency_;
    std::uint64_t nextId_{1};
    std::uint64_t completionTick_{0};
    std::uint64_t activeTransfer_{0};
    std::uint64_t completedTransfers_{0};
};

struct IOMetrics {
    std::uint64_t pollingCycles{0};
    std::uint64_t interruptCycles{0};
    std::uint64_t dmaCycles{0};
    std::uint64_t cpuCyclesConsumed{0};
};

class HardwareSubsystem : public ISubsystem {
public:
    explicit HardwareSubsystem(std::size_t coreCount = 1);

    void initialize() override;
    void onTick(Clock::Tick tick) override;
    void reset() override;

    void switchMode(HardwareMode mode);
    [[nodiscard]] HardwareMode mode() const noexcept;

    void setSMPCores(std::size_t coreCount);
    [[nodiscard]] std::size_t coreCount() const noexcept;
    [[nodiscard]] const std::vector<CPUCore>& cores() const noexcept;

    CPUCore* scheduleCore(std::size_t preferredCore = 0);
    void releaseCore(std::size_t coreId);

    InterruptVectorTable& ivt() noexcept;
    SystemCallTable& systemCalls() noexcept;
    HardwareTimer& timer() noexcept;

    DeviceController& addDevice(std::string name,
                                IOMode mode,
                                std::uint64_t latencyTicks);

    [[nodiscard]] const IOMetrics& ioMetrics() const noexcept;

private:
    void bootstrap();

    HardwareMode mode_{HardwareMode::KERNEL_MODE};
    std::vector<CPUCore> cores_;
    InterruptVectorTable ivt_;
    SystemCallTable systemCalls_;
    HardwareTimer timer_;
    std::vector<std::unique_ptr<DeviceController>> devices_;
    IOMetrics ioMetrics_;
};

} // namespace ossim::hardware
