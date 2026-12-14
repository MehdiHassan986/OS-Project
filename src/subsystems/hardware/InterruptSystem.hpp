#pragma once

#include <array>
#include <cstdint>
#include <functional>
#include <string>
#include <unordered_map>

namespace ossim::hardware {

enum class InterruptVector : std::uint16_t {
    DIVIDE_ERROR = 0,
    TIMER = 32,
    KEYBOARD = 33,
    DISK = 35,
    NETWORK = 36,
    DMA_COMPLETE = 37,
    SYSTEM_CALL = 128
};

using InterruptHandler = std::function<void(std::uint64_t tick)>;

class InterruptVectorTable {
public:
    void registerHandler(InterruptVector vector, InterruptHandler handler);
    void unregisterHandler(InterruptVector vector);
    void dispatch(InterruptVector vector, std::uint64_t tick);

private:
    std::unordered_map<std::uint16_t, InterruptHandler> handlers_;
};

class HardwareTimer {
public:
    void setInterval(std::uint64_t ticks) noexcept;
    [[nodiscard]] std::uint64_t interval() const noexcept;

    bool onTick(std::uint64_t tick);
    void reset() noexcept;

private:
    std::uint64_t interval_{10};
};

using SystemCallHandler = std::function<void(const std::string& arguments)>;

class SystemCallTable {
public:
    void registerCall(std::uint64_t number,
                      std::string name,
                      SystemCallHandler handler);

    void dispatch(std::uint64_t number, const std::string& arguments);

private:
    struct Entry {
        std::string name;
        SystemCallHandler handler;
    };

    std::unordered_map<std::uint64_t, Entry> calls_;
};

} // namespace ossim::hardware
