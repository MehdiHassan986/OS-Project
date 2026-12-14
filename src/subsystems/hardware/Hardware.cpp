#include "subsystems/hardware/Hardware.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace ossim::hardware {

DeviceController::DeviceController(std::string name,
                                   IOMode mode,
                                   std::uint64_t transferLatency)
    : name_(std::move(name)),
      mode_(mode),
      transferLatency_(transferLatency == 0 ? 1 : transferLatency) {}

void DeviceController::reset() {
    nextId_ = 1;
    completionTick_ = 0;
    activeTransfer_ = 0;
    completedTransfers_ = 0;
}

std::uint64_t DeviceController::startTransfer(std::uint64_t tick) {
    activeTransfer_ = nextId_++;
    completionTick_ = tick + transferLatency_;
    return activeTransfer_;
}

bool DeviceController::poll(std::uint64_t tick) {
    if (activeTransfer_ != 0 && tick >= completionTick_) {
        activeTransfer_ = 0;
        ++completedTransfers_;
        return true;
    }
    return false;
}

std::uint64_t DeviceController::completedTransfers() const noexcept {
    return completedTransfers_;
}

IOMode DeviceController::mode() const noexcept { return mode_; }
const std::string& DeviceController::name() const noexcept { return name_; }

HardwareSubsystem::HardwareSubsystem(std::size_t coreCount) {
    setSMPCores(coreCount);
}

void HardwareSubsystem::initialize() {
    bootstrap();
}

void HardwareSubsystem::onTick(Clock::Tick tick) {
    if (timer_.onTick(tick)) {
        ivt_.dispatch(InterruptVector::TIMER, tick);
    }

    for (const auto& device : devices_) {
        if (!device->poll(tick)) continue;

        switch (device->mode()) {
            case IOMode::PROGRAMMED_POLLING:
                ++ioMetrics_.pollingCycles;
                ++ioMetrics_.cpuCyclesConsumed;
                break;
            case IOMode::INTERRUPT_DRIVEN:
                ++ioMetrics_.interruptCycles;
                ivt_.dispatch(InterruptVector::DISK, tick);
                break;
            case IOMode::DMA:
                ++ioMetrics_.dmaCycles;
                ivt_.dispatch(InterruptVector::DMA_COMPLETE, tick);
                break;
        }
    }
}

void HardwareSubsystem::reset() {
    mode_ = HardwareMode::KERNEL_MODE;
    ioMetrics_ = {};
    timer_.reset();
    for (auto& core : cores_) {
        core.busy = false;
        core.mode = HardwareMode::KERNEL_MODE;
    }
    for (auto& device : devices_) device->reset();
}

void HardwareSubsystem::bootstrap() {
    mode_ = HardwareMode::KERNEL_MODE;

    ivt_.registerHandler(InterruptVector::TIMER,
                         [](Clock::Tick tick) {
                             (void)tick;
                         });

    systemCalls_.registerCall(1, "exit",
                              [](const std::string&) {});
    systemCalls_.registerCall(2, "fork",
                              [](const std::string&) {});
    systemCalls_.registerCall(3, "wait",
                              [](const std::string&) {});
}

void HardwareSubsystem::switchMode(HardwareMode mode) {
    mode_ = mode;
    for (auto& core : cores_) core.mode = mode;
}

HardwareMode HardwareSubsystem::mode() const noexcept { return mode_; }

void HardwareSubsystem::setSMPCores(std::size_t coreCount) {
    if (coreCount == 0) throw std::invalid_argument("CPU core count cannot be zero");
    cores_.clear();
    cores_.reserve(coreCount);
    for (std::size_t i = 0; i < coreCount; ++i) {
        cores_.push_back(CPUCore{i, false, HardwareMode::KERNEL_MODE});
    }
}

std::size_t HardwareSubsystem::coreCount() const noexcept { return cores_.size(); }
const std::vector<CPUCore>& HardwareSubsystem::cores() const noexcept { return cores_; }

CPUCore* HardwareSubsystem::scheduleCore(std::size_t preferredCore) {
    if (!cores_.empty() && preferredCore < cores_.size() && !cores_[preferredCore].busy) {
        cores_[preferredCore].busy = true;
        return &cores_[preferredCore];
    }
    for (auto& core : cores_) {
        if (!core.busy) {
            core.busy = true;
            return &core;
        }
    }
    return nullptr;
}

void HardwareSubsystem::releaseCore(std::size_t coreId) {
    if (coreId < cores_.size()) cores_[coreId].busy = false;
}

InterruptVectorTable& HardwareSubsystem::ivt() noexcept { return ivt_; }
SystemCallTable& HardwareSubsystem::systemCalls() noexcept { return systemCalls_; }
HardwareTimer& HardwareSubsystem::timer() noexcept { return timer_; }

DeviceController& HardwareSubsystem::addDevice(std::string name,
                                               IOMode mode,
                                               std::uint64_t latencyTicks) {
    devices_.push_back(std::make_unique<DeviceController>(
        std::move(name), mode, latencyTicks));
    return *devices_.back();
}

const IOMetrics& HardwareSubsystem::ioMetrics() const noexcept { return ioMetrics_; }

} // namespace ossim::hardware
