#include "core/Event.hpp"

#include <stdexcept>

namespace ossim {

void EventQueue::schedule(Clock::Tick time, EventType type,
                          std::string payload, std::size_t subsystemId) {
    queue_.push(Event{time, nextSequence_++, type, subsystemId, std::move(payload)});
}

bool EventQueue::empty() const noexcept { return queue_.empty(); }
std::size_t EventQueue::size() const noexcept { return queue_.size(); }

const Event& EventQueue::next() const {
    if (queue_.empty()) throw std::out_of_range("event queue is empty");
    return queue_.top();
}

Event EventQueue::pop() {
    if (queue_.empty()) throw std::out_of_range("event queue is empty");
    Event event = queue_.top();
    queue_.pop();
    return event;
}

void EventQueue::registerHandler(EventType type, Handler handler) {
    handlers_[type] = std::move(handler);
}

void EventQueue::dispatch(const Event& event) {
    auto it = handlers_.find(event.type);
    if (it != handlers_.end() && it->second) {
        it->second(event);
    }
}

} // namespace ossim
