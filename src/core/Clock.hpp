#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <utility>
#include <vector>

namespace ossim {

class Clock {
public:
    using Tick = std::uint64_t;
    using Handler = std::function<void(Tick)>;

    void reset() noexcept;
    [[nodiscard]] Tick now() const noexcept;
    void tick();
    void advance(Tick ticks);

    std::size_t registerHandler(Handler handler);
    void unregisterHandler(std::size_t id);

    [[nodiscard]] bool isRunning() const noexcept;
    void start() noexcept;
    void stop() noexcept;

private:
    Tick currentTick_{0};
    bool running_{false};
    std::size_t nextHandlerId_{0};
    std::vector<std::pair<std::size_t, Handler>> handlers_;
};

} // namespace ossim
