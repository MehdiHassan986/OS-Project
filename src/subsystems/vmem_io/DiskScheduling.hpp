#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace ossim::vmem_io {

enum class DiskAlgorithm { FCFS, SSTF, SCAN, CSCAN };

struct DiskResult {
    std::vector<std::uint64_t> sequence;
    std::uint64_t totalMovement{0};
};

DiskResult fcfs(std::uint64_t head, const std::vector<std::uint64_t>& requests);
DiskResult sstf(std::uint64_t head, const std::vector<std::uint64_t>& requests);
DiskResult scan(std::uint64_t head, std::uint64_t cylinderCount,
                const std::vector<std::uint64_t>& requests);
DiskResult cscan(std::uint64_t head, std::uint64_t cylinderCount,
                 const std::vector<std::uint64_t>& requests);

} // namespace ossim::vmem_io
