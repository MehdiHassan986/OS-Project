#include "subsystems/deadlock/BankersAlgorithm.hpp"
#include "subsystems/scheduler/Scheduler.hpp"
#include "subsystems/vmem_io/DiskScheduling.hpp"

#include <cassert>
#include <memory>

int main() {
    ossim::deadlock::BankersAlgorithm banker(
        {3, 3, 2},
        {{0,1,0},{2,0,0},{3,0,2},{2,1,1},{0,0,2}},
        {{7,5,3},{3,2,2},{9,0,2},{2,2,2},{4,3,3}});
    assert(banker.isSafeState());
    assert(banker.requestResources(1, {1,0,2}));

    ossim::scheduler::RoundRobinScheduler rr(2);
    auto p = std::make_shared<ossim::PCB>();
    p->pid = 1;
    p->arrivalTime = 0;
    p->burstTime = 5;
    p->remainingTime = 5;
    rr.addProcess(p);
    rr.selectNext(0);
    assert(p->remainingTime == 3);

    ossim::vmem_io::DiskResult fcfs = ossim::vmem_io::fcfs(50, {82,170,43,140,24,16,190});
    assert(fcfs.sequence.size() == 7);
    assert(fcfs.totalMovement > 0);
}
