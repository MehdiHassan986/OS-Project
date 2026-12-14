#include "core/Telemetry.hpp"

#include <fstream>

namespace ossim {

void TraceExporter::recordGantt(const GanttSlice& slice) { gantt_.push_back(slice); }
void TraceExporter::recordPageTable(const PageTableSnapshot& snapshot) { pages_.push_back(snapshot); }
void TraceExporter::recordRagMatrix(const std::string& jsonMatrix) { ragMatrices_.push_back(jsonMatrix); }
void TraceExporter::recordDiskMovement(const DiskHeadMovement& movement) { diskMovements_.push_back(movement); }

void TraceExporter::write(const std::string& path) const {
    std::ofstream file(path);
    if (!file) return;

    file << "{\n";
    file << "  \"gantt\": [";
    for (std::size_t i = 0; i < gantt_.size(); ++i) {
        const auto& s = gantt_[i];
        if (i) file << ',';
        file << "{\"start\":" << s.start << ",\"end\":" << s.end
             << ",\"owner\":\"" << s.owner << "\",\"state\":\"" << s.state << "\"}";
    }
    file << "],\n  \"pageTables\": [";
    for (std::size_t i = 0; i < pages_.size(); ++i) {
        const auto& p = pages_[i];
        if (i) file << ',';
        file << "{\"tick\":" << p.tick << ",\"pid\":" << p.pid
             << ",\"frameNumbers\":[";
        for (std::size_t j = 0; j < p.frameNumbers.size(); ++j) {
            if (j) file << ',';
            file << p.frameNumbers[j];
        }
        file << "],\"validBits\":[";
        for (std::size_t j = 0; j < p.validBits.size(); ++j) {
            if (j) file << ',';
            file << (p.validBits[j] ? "true" : "false");
        }
        file << "]}";
    }
    file << "],\n  \"ragMatrices\": [";
    for (std::size_t i = 0; i < ragMatrices_.size(); ++i) {
        if (i) file << ',';
        file << ragMatrices_[i];
    }
    file << "],\n  \"diskMovements\": [";
    for (std::size_t i = 0; i < diskMovements_.size(); ++i) {
        const auto& d = diskMovements_[i];
        if (i) file << ',';
        file << "{\"tick\":" << d.tick << ",\"fromCylinder\":" << d.fromCylinder
             << ",\"toCylinder\":" << d.toCylinder << "}";
    }
    file << "]\n}\n";
}

} // namespace ossim
