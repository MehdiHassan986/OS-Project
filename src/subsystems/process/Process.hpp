#pragma once

#include "core/PCB.hpp"
#include <memory>
#include <vector>

namespace ossim::process {

class ProcessManager {
public:
    std::shared_ptr<PCB> forkProcess(std::shared_ptr<PCB> parent);
    void wait(std::shared_ptr<PCB> parent, std::shared_ptr<PCB> child);
    void sleep(std::shared_ptr<PCB> process, std::uint64_t ticks);
    void exitProcess(std::shared_ptr<PCB> process);
private:
    std::uint64_t nextPid_{1};
};

} // namespace ossim::process
