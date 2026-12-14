#pragma once

#include "core/Clock.hpp"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

namespace ossim {

enum class EventType : std::uint8_t {
    PROCESS_ARRIVAL,
    PROCESS_TERMINATED,
    TIMER_INTERRUPT,
    IO_REQUEST,
    IO_COMPLETION,
    PAGE_FAULT,
    MESSAGE_SENT,
    MESSAGE_RECEIVED,
    RESOURCE_REQUEST,
    RESOURCE_RELEASE,
    THREAD_READY,
    THREAD_COMPLETED,
    CUSTOM
};

struct Event {
    Clock::Tick time{0};
    std::uint64_t sequence{0};
    EventType type{EventType::CUSTOM};
    std::size_t subsystemId{0};
    std::string payload;

    bool operator>(const Event& other) const noexcept {
        if (time != other.time) return time > other.time;
        return sequence > other.sequence;
    }
};

class EventQueue {
public:
    using Handler = std::function<void(const Event&)>;

    void schedule(Clock::Tick time, EventType type,
                  std::string payload = {}, std::size_t subsystemId = 0);
    [[nodiscard]] bool empty() const noexcept;
    [[nodiscard]] std::size_t size() const noexcept;
    [[nodiscard]] const Event& next() const;
    Event pop();
    void registerHandler(EventType type, Handler handler);
    void dispatch(const Event& event);

private:
    std::priority_queue<Event, std::vector<Event>, std::greater<Event>> queue_;
    std::uint64_t nextSequence_{0};
    std::unordered_map<EventType, Handler> handlers_;
};

} // namespace ossim
