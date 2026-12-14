#include "subsystems/hardware/Hardware.hpp"

#include <cassert>

int main() {
    ossim::hardware::HardwareSubsystem hardware(2);
    hardware.initialize();

    assert(hardware.coreCount() == 2);
    auto* core = hardware.scheduleCore();
    assert(core != nullptr);
    assert(core->busy);
    hardware.releaseCore(core->id);
    assert(!core->busy);

    hardware.switchMode(ossim::hardware::HardwareMode::USER_MODE);
    assert(hardware.mode() == ossim::hardware::HardwareMode::USER_MODE);

    hardware.timer().setInterval(5);
    assert(hardware.timer().interval() == 5);

    auto& disk = hardware.addDevice("TestDisk",
                                    ossim::hardware::IOMode::DMA,
                                    3);
    std::uint64_t transfer = disk.startTransfer(10);
    assert(transfer == 1);
    assert(!disk.poll(12));
    assert(disk.poll(13));
    assert(disk.completedTransfers() == 1);
}
