#include "core/Clock.hpp"

#include <algorithm>
#include <utility>

namespace ossim {

void Clock::reset() noexcept {
    currentTick_ = 0;
    running_ = false;
}

Clock::Tick Clock::now() const noexcept {
    return currentTick_;
}

void Clock::tick() {
    ++currentTick_;
    for (const auto& [id, handler] : handlers_) {
        if (handler) {
            handler(currentTick_);
        }
    }
}

void Clock::advance(Tick ticks) {
    for (Tick i = 0; i < ticks; ++i) {
        tick();
    }
}

std::size_t Clock::registerHandler(Handler handler) {
    const std::size_t id = nextHandlerId_++;
    handlers_.emplace_back(id, std::move(handler));
    return id;
}

void Clock::unregisterHandler(std::size_t id) {
    handlers_.erase(std::remove_if(handlers_.begin(), handlers_.end(),
        [id](const auto& entry) { return entry.first == id; }), handlers_.end());
}

bool Clock::isRunning() const noexcept { return running_; }
void Clock::start() noexcept { running_ = true; }
void Clock::stop() noexcept { running_ = false; }

} // namespace ossim
