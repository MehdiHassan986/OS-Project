#include "subsystems/vmem_io/DiskScheduling.hpp"

#include <algorithm>
#include <cstdlib>

namespace ossim::vmem_io {

DiskResult fcfs(std::uint64_t head, const std::vector<std::uint64_t>& requests) {
    DiskResult result{requests, 0};
    std::uint64_t current = head;
    for (std::uint64_t cylinder : result.sequence) {
        result.totalMovement += cylinder >= current ? cylinder - current : current - cylinder;
        current = cylinder;
    }
    return result;
}

DiskResult sstf(std::uint64_t head, const std::vector<std::uint64_t>& requests) {
    DiskResult result;
    std::vector<std::uint64_t> pending = requests;
    std::uint64_t current = head;
    while (!pending.empty()) {
        auto nearest = std::min_element(pending.begin(), pending.end(),
            [current](std::uint64_t a, std::uint64_t b) {
                std::uint64_t da = a >= current ? a - current : current - a;
                std::uint64_t db = b >= current ? b - current : current - b;
                return da < db;
            });
        std::uint64_t cylinder = *nearest;
        result.sequence.push_back(cylinder);
        result.totalMovement += cylinder >= current ? cylinder - current : current - cylinder;
        current = cylinder;
        pending.erase(nearest);
    }
    return result;
}

DiskResult scan(std::uint64_t head, std::uint64_t cylinderCount,
                const std::vector<std::uint64_t>& requests) {
    DiskResult result;
    std::vector<std::uint64_t> higher, lower;
    for (std::uint64_t cylinder : requests) {
        if (cylinder >= head) higher.push_back(cylinder); else lower.push_back(cylinder);
    }
    std::sort(higher.begin(), higher.end());
    std::sort(lower.rbegin(), lower.rend());
    std::uint64_t current = head;
    for (std::uint64_t cylinder : higher) {
        result.sequence.push_back(cylinder);
        result.totalMovement += cylinder - current;
        current = cylinder;
    }
    if (cylinderCount > current) {
        result.totalMovement += cylinderCount - 1 - current;
        current = cylinderCount - 1;
    }
    for (std::uint64_t cylinder : lower) {
        result.sequence.push_back(cylinder);
        result.totalMovement += current >= cylinder ? current - cylinder : cylinder - current;
        current = cylinder;
    }
    return result;
}

DiskResult cscan(std::uint64_t head, std::uint64_t cylinderCount,
                 const std::vector<std::uint64_t>& requests) {
    DiskResult result;
    std::vector<std::uint64_t> higher, lower;
    for (std::uint64_t cylinder : requests) {
        if (cylinder >= head) higher.push_back(cylinder); else lower.push_back(cylinder);
    }
    std::sort(higher.begin(), higher.end());
    std::sort(lower.begin(), lower.end());
    std::uint64_t current = head;
    for (std::uint64_t cylinder : higher) {
        result.sequence.push_back(cylinder);
        result.totalMovement += cylinder - current;
        current = cylinder;
    }
    if (cylinderCount > 0) {
        result.totalMovement += cylinderCount - 1 - current;
        current = 0;
        result.totalMovement += cylinderCount - 1;
    }
    for (std::uint64_t cylinder : lower) {
        result.sequence.push_back(cylinder);
        result.totalMovement += cylinder - current;
        current = cylinder;
    }
    return result;
}

} // namespace ossim::vmem_io
