#include "core/ConfigLoader.hpp"
#include "core/SimulatorEngine.hpp"
#include "subsystems/hardware/Hardware.hpp"

#include <filesystem>
#include <iomanip>
#include <iostream>
#include <string>

using namespace ossim;

static void printBanner() {
    std::cout << "========================================\n"
              << "   C++ Operating Systems Simulator\n"
              << "   CSC-301 - Theory & Lab\n"
              << "========================================\n";
}

static void printProcessTable(const ScenarioConfig& config) {
    std::cout << std::left << std::setw(8) << "PID"
              << std::setw(10) << "Arrival"
              << std::setw(8) << "Burst"
              << std::setw(10) << "Priority" << '\n';
    std::cout << std::string(36, '-') << '\n';

    for (const auto& pcb : config.processes) {
        std::cout << std::left << std::setw(8) << pcb->pid
                  << std::setw(10) << pcb->arrivalTime
                  << std::setw(8) << pcb->burstTime
                  << std::setw(10) << pcb->priority << '\n';
    }
}

int main(int argc, char* argv[]) {
    printBanner();

    std::string scenario = "config/scenarios/01_cpu_comparison.json";
    if (argc >= 3 && std::string(argv[1]) == "--scenario") {
        scenario = argv[2];
    } else if (argc >= 2) {
        scenario = argv[1];
    }

    try {
        ScenarioConfig config = ConfigLoader::load(scenario);
        SimulatorEngine engine(SimulationMode::INTERACTIVE);
        engine.loadProcesses(config.processes);

        auto hardware = std::make_shared<hardware::HardwareSubsystem>(2);
        hardware->timer().setInterval(10);
        hardware->addDevice("PollingDisk", hardware::IOMode::PROGRAMMED_POLLING, 4);
        hardware->addDevice("InterruptDisk", hardware::IOMode::INTERRUPT_DRIVEN, 4);
        hardware->addDevice("DMAController", hardware::IOMode::DMA, 4);
        engine.registerSubsystem("hardware", hardware);

        hardware->ivt().registerHandler(hardware::InterruptVector::SYSTEM_CALL,
            [](std::uint64_t tick) { (void)tick; });

        std::cout << "Hardware mode: SMP with " << hardware->coreCount() << " cores\n";
        std::cout << "Timer interval: " << hardware->timer().interval() << " ticks\n\n";

        std::cout << "Scenario: " << config.name << '\n'
                  << "Configuration: " << scenario << '\n'
                  << "Maximum ticks: " << config.maxTicks << "\n\n";
        printProcessTable(config);

        std::cout << "\nCommands: [s] step  [r] run  [q] quit\n";

        char command = ' ';
        while (std::cin >> command && command != 'q') {
            if (command == 's') {
                engine.step();
                std::cout << "tick=" << engine.currentTick() << '\n';
            } else if (command == 'r') {
                engine.runUntil(config.maxTicks);
                std::cout << "Run complete at tick=" << engine.currentTick() << '\n';

                engine.telemetry().recordGantt(
                    GanttSlice{0, engine.currentTick(), "CPU", "SIMULATION_COMPLETE"});
                std::filesystem::create_directories("output");
                engine.telemetry().write("output/trace.json");
                std::cout << "Trace exported to output/trace.json\n";
                break;
            } else {
                std::cout << "Unknown command. Use s, r, or q.\n";
            }
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
