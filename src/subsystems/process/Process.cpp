#include "subsystems/process/Process.hpp"

namespace ossim::process {

std::shared_ptr<PCB> ProcessManager::forkProcess(std::shared_ptr<PCB> parent) {
    auto child=std::make_shared<PCB>(*parent);
    child->pid=static_cast<std::int64_t>(nextPid_++);
    child->ppid=parent->pid;
    child->state=ProcessState::NEW;
    child->children.clear();
    parent->children.push_back(child);
    return child;
}
void ProcessManager::wait(std::shared_ptr<PCB> parent,std::shared_ptr<PCB> child) {
    if(child && child->state==ProcessState::TERMINATED) parent->state=ProcessState::READY;
}
void ProcessManager::sleep(std::shared_ptr<PCB> process,std::uint64_t ticks) { (void)ticks; if(process) process->state=ProcessState::WAITING; }
void ProcessManager::exitProcess(std::shared_ptr<PCB> process) { if(process) process->state=ProcessState::TERMINATED; }

} // namespace ossim::process
