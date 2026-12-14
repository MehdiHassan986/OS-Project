#pragma once

#include "core/Clock.hpp"
#include "core/Event.hpp"
#include "core/PCB.hpp"
#include "core/Telemetry.hpp"

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace ossim {

enum class SimulationMode : std::uint8_t { TRACE, INTERACTIVE, LIVE_POSIX };

class ISubsystem {
public:
    virtual ~ISubsystem() = default;
    virtual void initialize() = 0;
    virtual void onTick(Clock::Tick tick) = 0;
    virtual void reset() = 0;
};

class SimulatorEngine {
public:
    explicit SimulatorEngine(SimulationMode mode = SimulationMode::TRACE);

    void registerSubsystem(const std::string& name, std::shared_ptr<ISubsystem> subsystem);
    void loadProcesses(const std::vector<std::shared_ptr<PCB>>& processes);
    void run();
    void runUntil(Clock::Tick targetTick);
    void step();
    void stop();
    void reset();

    [[nodiscard]] Clock::Tick currentTick() const noexcept;
    [[nodiscard]] SimulationMode mode() const noexcept;
    [[nodiscard]] const std::vector<std::shared_ptr<PCB>>& processes() const noexcept;
    [[nodiscard]] EventQueue& events() noexcept;
    [[nodiscard]] TraceExporter& telemetry() noexcept;

private:
    Clock clock_;
    EventQueue events_;
    TraceExporter telemetry_;
    SimulationMode mode_;
    bool stopped_{false};
    std::unordered_map<std::string, std::shared_ptr<ISubsystem>> subsystems_;
    std::vector<std::shared_ptr<PCB>> processes_;
};

} // namespace ossim
