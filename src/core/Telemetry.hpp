#pragma once

#include "core/Clock.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace ossim {

struct GanttSlice {
    Clock::Tick start{};
    Clock::Tick end{};
    std::string owner;
    std::string state;
};

struct PageTableSnapshot {
    Clock::Tick tick{};
    int pid{};
    std::vector<int> frameNumbers;
    std::vector<bool> validBits;
};

struct DiskHeadMovement {
    Clock::Tick tick{};
    int fromCylinder{};
    int toCylinder{};
};

class TraceExporter {
public:
    void recordGantt(const GanttSlice& slice);
    void recordPageTable(const PageTableSnapshot& snapshot);
    void recordRagMatrix(const std::string& jsonMatrix);
    void recordDiskMovement(const DiskHeadMovement& movement);
    void write(const std::string& path) const;

private:
    std::vector<GanttSlice> gantt_;
    std::vector<PageTableSnapshot> pages_;
    std::vector<std::string> ragMatrices_;
    std::vector<DiskHeadMovement> diskMovements_;
};

} // namespace ossim
