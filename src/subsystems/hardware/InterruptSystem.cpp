#include "subsystems/hardware/InterruptSystem.hpp"

#include <stdexcept>
#include <utility>

namespace ossim::hardware {

void InterruptVectorTable::registerHandler(InterruptVector vector,
                                           InterruptHandler handler) {
    handlers_[static_cast<std::uint16_t>(vector)] = std::move(handler);
}

void InterruptVectorTable::unregisterHandler(InterruptVector vector) {
    handlers_.erase(static_cast<std::uint16_t>(vector));
}

void InterruptVectorTable::dispatch(InterruptVector vector, std::uint64_t tick) {
    auto entry = handlers_.find(static_cast<std::uint16_t>(vector));
    if (entry != handlers_.end() && entry->second) {
        entry->second(tick);
    }
}

void HardwareTimer::setInterval(std::uint64_t ticks) noexcept {
    interval_ = ticks == 0 ? 1 : ticks;
}

std::uint64_t HardwareTimer::interval() const noexcept {
    return interval_;
}

bool HardwareTimer::onTick(std::uint64_t tick) {
    return tick > 0 && tick % interval_ == 0;
}

void HardwareTimer::reset() noexcept {
    interval_ = 10;
}

void SystemCallTable::registerCall(std::uint64_t number,
                                   std::string name,
                                   SystemCallHandler handler) {
    calls_[number] = Entry{std::move(name), std::move(handler)};
}

void SystemCallTable::dispatch(std::uint64_t number,
                               const std::string& arguments) {
    auto entry = calls_.find(number);
    if (entry == calls_.end()) {
        throw std::invalid_argument("unknown system call number: " +
                                    std::to_string(number));
    }
    if (!entry->second.handler) {
        throw std::runtime_error("system call has no handler: " +
                                 entry->second.name);
    }
    entry->second.handler(arguments);
}

} // namespace ossim::hardware
