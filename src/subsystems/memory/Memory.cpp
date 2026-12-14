#include "subsystems/memory/Memory.hpp"

#include <algorithm>

namespace ossim::memory {

ContiguousAllocator::ContiguousAllocator(std::uint64_t totalBytes)
    : totalBytes_(totalBytes) { reset(); }
void ContiguousAllocator::reset() { free_ = {{0,totalBytes_}}; }
std::uint64_t ContiguousAllocator::allocate(std::uint64_t bytes) {
    if (bytes == 0) return 0;
    for (auto& block : free_) if (block.second >= bytes) {
        std::uint64_t base = block.first;
        block.first += bytes; block.second -= bytes;
        if (block.second == 0) free_.erase(std::find(free_.begin(), free_.end(), block));
        return base;
    }
    return 0;
}
void ContiguousAllocator::release(std::uint64_t base) {
    free_.push_back({base,1});
    std::sort(free_.begin(),free_.end());
}

SimulatedArena::SimulatedArena(std::uint64_t size) : arena_(size,0) {}
std::uint64_t SimulatedArena::mallocBytes(std::uint64_t size) {
    for (std::uint64_t i=0; i+size<=arena_.size(); ++i)
        if (!allocated_.count(i)) { allocated_[i]=size; return i; }
    return 0;
}
std::uint64_t SimulatedArena::callocBytes(std::uint64_t count,std::uint64_t size) {
    std::uint64_t address=mallocBytes(count*size); if(address) std::fill(arena_.begin()+address, arena_.begin()+address+count*size,0); return address;
}
std::uint64_t SimulatedArena::reallocBytes(std::uint64_t address,std::uint64_t size) {
    freeBytes(address); return mallocBytes(size);
}
void SimulatedArena::freeBytes(std::uint64_t address) { allocated_.erase(address); }

PageReplacement::PageReplacement(std::size_t frames) : frames_(frames) {}
std::size_t PageReplacement::access(std::uint64_t page) {
    ++clockTicks_;
    auto it=std::find(fifo_.begin(),fifo_.end(),page);
    if(it!=fifo_.end()) { lru_[page]=clockTicks_; return fifo_.size(); }
    ++faults_; 
    if(fifo_.size()<frames_) { fifo_.push_back(page); lru_[page]=clockTicks_; }
    else { fifo_.pop_front(); fifo_.push_back(page); lru_[page]=clockTicks_; }
    return fifo_.size();
}
std::uint64_t PageReplacement::faults() const noexcept { return faults_; }

} // namespace ossim::memory
