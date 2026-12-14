#include "core/SimulatorEngine.hpp"

namespace ossim {

SimulatorEngine::SimulatorEngine(SimulationMode mode) : mode_(mode) {}

void SimulatorEngine::registerSubsystem(const std::string& name,
                                        std::shared_ptr<ISubsystem> subsystem) {
    if (subsystem) {
        subsystem->initialize();
        subsystems_[name] = std::move(subsystem);
    }
}

void SimulatorEngine::loadProcesses(const std::vector<std::shared_ptr<PCB>>& processes) {
    processes_ = processes;
}

void SimulatorEngine::run() {
    stopped_ = false;
    clock_.start();
    while (!stopped_ && clock_.isRunning()) {
        step();
    }
}

void SimulatorEngine::runUntil(Clock::Tick targetTick) {
    stopped_ = false;
    clock_.start();
    while (!stopped_ && clock_.now() < targetTick) {
        step();
    }
}

void SimulatorEngine::step() {
    clock_.tick();

    while (!events_.empty() && events_.next().time <= clock_.now()) {
        Event event = events_.pop();
        events_.dispatch(event);
    }

    for (const auto& [name, subsystem] : subsystems_) {
        (void)name;
        if (subsystem) subsystem->onTick(clock_.now());
    }
}

void SimulatorEngine::stop() {
    stopped_ = true;
    clock_.stop();
}

void SimulatorEngine::reset() {
    stop();
    clock_.reset();
    for (const auto& [name, subsystem] : subsystems_) {
        (void)name;
        if (subsystem) subsystem->reset();
    }
}

Clock::Tick SimulatorEngine::currentTick() const noexcept { return clock_.now(); }
SimulationMode SimulatorEngine::mode() const noexcept { return mode_; }
const std::vector<std::shared_ptr<PCB>>& SimulatorEngine::processes() const noexcept { return processes_; }
EventQueue& SimulatorEngine::events() noexcept { return events_; }
TraceExporter& SimulatorEngine::telemetry() noexcept { return telemetry_; }

} // namespace ossim
