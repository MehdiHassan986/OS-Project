#include "subsystems/scheduler/Scheduler.hpp"

#include <algorithm>
#include <limits>

namespace ossim::scheduler {

void FcfsScheduler::addProcess(std::shared_ptr<PCB> process) { ready_.push_back(std::move(process)); }

std::shared_ptr<PCB> FcfsScheduler::selectNext(std::uint64_t tick) {
    if (ready_.empty()) return nullptr;
    auto it = std::min_element(ready_.begin(), ready_.end(),
        [](const auto& a, const auto& b) { return a->arrivalTime < b->arrivalTime; });
    if ((*it)->arrivalTime > tick) return nullptr;
    auto process = *it;
    ready_.erase(it);
    gantt_.push_back({tick, tick + process->burstTime, process->pid});
    busyTicks_ += process->burstTime;
    process->completionTime = tick + process->burstTime;
    process->turnaroundTime = process->completionTime - process->arrivalTime;
    process->waitingTime = process->turnaroundTime - process->burstTime;
    process->responseTime = tick - process->arrivalTime;
    ++metrics_.contextSwitches;
    return process;
}

SchedulingMetrics FcfsScheduler::metrics() const {
    if (gantt_.empty()) return metrics_;
    SchedulingMetrics result = metrics_;
    return result;
}

std::vector<GanttRecord> FcfsScheduler::gantt() const { return gantt_; }
std::string FcfsScheduler::name() const { return "FCFS"; }

void SjfScheduler::addProcess(std::shared_ptr<PCB> process) { ready_.push_back(std::move(process)); }

std::shared_ptr<PCB> SjfScheduler::selectNext(std::uint64_t tick) {
    auto it = ready_.end();
    std::uint64_t shortest = std::numeric_limits<std::uint64_t>::max();
    for (auto candidate = ready_.begin(); candidate != ready_.end(); ++candidate) {
        if ((*candidate)->arrivalTime <= tick && (*candidate)->burstTime < shortest) {
            shortest = (*candidate)->burstTime;
            it = candidate;
        }
    }
    if (it == ready_.end()) return nullptr;
    auto process = *it;
    ready_.erase(it);
    gantt_.push_back({tick, tick + process->burstTime, process->pid});
    process->completionTime = tick + process->burstTime;
    process->turnaroundTime = process->completionTime - process->arrivalTime;
    process->waitingTime = process->turnaroundTime - process->burstTime;
    process->responseTime = tick - process->arrivalTime;
    ++metrics_.contextSwitches;
    return process;
}

SchedulingMetrics SjfScheduler::metrics() const { return metrics_; }
std::vector<GanttRecord> SjfScheduler::gantt() const { return gantt_; }
std::string SjfScheduler::name() const { return "SJF"; }

RoundRobinScheduler::RoundRobinScheduler(std::uint64_t quantum) : quantum_(quantum == 0 ? 1 : quantum) {}
void RoundRobinScheduler::addProcess(std::shared_ptr<PCB> process) { ready_.push_back(std::move(process)); }

std::shared_ptr<PCB> RoundRobinScheduler::selectNext(std::uint64_t tick) {
    if (ready_.empty()) return nullptr;
    auto process = ready_.front();
    ready_.erase(ready_.begin());
    if (process->arrivalTime > tick) return nullptr;
    std::uint64_t slice = std::min(quantum_, process->remainingTime);
    gantt_.push_back({tick, tick + slice, process->pid});
    process->remainingTime -= slice;
    if (!process->hasStarted) {
        process->hasStarted = true;
        process->responseTime = tick - process->arrivalTime;
    }
    if (process->remainingTime > 0) ready_.push_back(process);
    else {
        process->completionTime = tick + slice;
        process->turnaroundTime = process->completionTime - process->arrivalTime;
        process->waitingTime = process->turnaroundTime - process->burstTime;
    }
    ++metrics_.contextSwitches;
    return process;
}

SchedulingMetrics RoundRobinScheduler::metrics() const { return metrics_; }
std::vector<GanttRecord> RoundRobinScheduler::gantt() const { return gantt_; }
std::string RoundRobinScheduler::name() const { return "ROUND_ROBIN"; }

} // namespace ossim::scheduler
