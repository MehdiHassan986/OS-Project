#pragma once

#include "core/PCB.hpp"

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace ossim::scheduler {

struct SchedulingMetrics {
    double averageWaiting{0.0};
    double averageTurnaround{0.0};
    double averageResponse{0.0};
    double cpuUtilization{0.0};
    double throughput{0.0};
    std::uint64_t contextSwitches{0};
};

struct GanttRecord {
    std::uint64_t start{0};
    std::uint64_t end{0};
    std::int64_t pid{-1};
};

class SchedulerPolicy {
public:
    virtual ~SchedulerPolicy() = default;
    virtual void addProcess(std::shared_ptr<PCB> process) = 0;
    virtual std::shared_ptr<PCB> selectNext(std::uint64_t tick) = 0;
    virtual SchedulingMetrics metrics() const = 0;
    virtual std::vector<GanttRecord> gantt() const = 0;
    virtual std::string name() const = 0;
};

class FcfsScheduler : public SchedulerPolicy {
public:
    void addProcess(std::shared_ptr<PCB> process) override;
    std::shared_ptr<PCB> selectNext(std::uint64_t tick) override;
    SchedulingMetrics metrics() const override;
    std::vector<GanttRecord> gantt() const override;
    std::string name() const override;
private:
    std::vector<std::shared_ptr<PCB>> ready_;
    std::vector<GanttRecord> gantt_;
    SchedulingMetrics metrics_;
    std::uint64_t busyTicks_{0};
};

class SjfScheduler : public SchedulerPolicy {
public:
    void addProcess(std::shared_ptr<PCB> process) override;
    std::shared_ptr<PCB> selectNext(std::uint64_t tick) override;
    SchedulingMetrics metrics() const override;
    std::vector<GanttRecord> gantt() const override;
    std::string name() const override;
private:
    std::vector<std::shared_ptr<PCB>> ready_;
    std::vector<GanttRecord> gantt_;
    SchedulingMetrics metrics_;
};

class RoundRobinScheduler : public SchedulerPolicy {
public:
    explicit RoundRobinScheduler(std::uint64_t quantum = 2);
    void addProcess(std::shared_ptr<PCB> process) override;
    std::shared_ptr<PCB> selectNext(std::uint64_t tick) override;
    SchedulingMetrics metrics() const override;
    std::vector<GanttRecord> gantt() const override;
    std::string name() const override;
private:
    std::uint64_t quantum_;
    std::vector<std::shared_ptr<PCB>> ready_;
    std::vector<GanttRecord> gantt_;
    SchedulingMetrics metrics_;
};

} // namespace ossim::scheduler
