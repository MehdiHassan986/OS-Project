#include "core/Clock.hpp"
#include "core/Event.hpp"
#include "core/PCB.hpp"

#include <cassert>
#include <memory>

int main() {
    ossim::Clock clock;
    int ticksSeen = 0;
    clock.registerHandler([&](ossim::Clock::Tick tick) { ticksSeen = static_cast<int>(tick); });
    clock.advance(5);
    assert(clock.now() == 5);
    assert(ticksSeen == 5);

    ossim::EventQueue events;
    events.schedule(3, ossim::EventType::PROCESS_ARRIVAL, "P1");
    assert(events.size() == 1);
    assert(events.pop().payload == "P1");

    auto pcb = std::make_shared<ossim::PCB>();
    pcb->pid = 1;
    pcb->burstTime = 10;
    pcb->remainingTime = 10;
    assert(pcb->state == ossim::ProcessState::NEW);
}
