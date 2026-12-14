#pragma once

#include <cstddef>
#include <cstdint>
#include <deque>
#include <unordered_map>
#include <vector>

namespace ossim::memory {

class ContiguousAllocator {
public:
    explicit ContiguousAllocator(std::uint64_t totalBytes);
    void reset();
    [[nodiscard]] std::uint64_t allocate(std::uint64_t bytes);
    void release(std::uint64_t base);
private:
    std::uint64_t totalBytes_; 
    std::vector<std::pair<std::uint64_t,std::uint64_t>> free_; 
};

class SimulatedArena {
public:
    explicit SimulatedArena(std::uint64_t size);
    std::uint64_t mallocBytes(std::uint64_t size);
    std::uint64_t callocBytes(std::uint64_t count, std::uint64_t size);
    std::uint64_t reallocBytes(std::uint64_t address, std::uint64_t size);
    void freeBytes(std::uint64_t address);
private:
    std::vector<std::uint8_t> arena_; 
    std::unordered_map<std::uint64_t,std::uint64_t> allocated_; 
};

class PageReplacement {
public:
    explicit PageReplacement(std::size_t frames);
    std::size_t access(std::uint64_t page);
    [[nodiscard]] std::uint64_t faults() const noexcept;
private:
    std::size_t frames_; 
    std::deque<std::uint64_t> fifo_; 
    std::unordered_map<std::uint64_t,std::uint64_t> lru_; 
    std::uint64_t clockTicks_{0}; 
    std::uint64_t faults_{0}; 
};

} // namespace ossim::memory
