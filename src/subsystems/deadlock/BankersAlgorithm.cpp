#include "subsystems/deadlock/BankersAlgorithm.hpp"

#include <algorithm>

namespace ossim::deadlock {

BankersAlgorithm::BankersAlgorithm(std::vector<std::uint64_t> available,
                                   std::vector<std::vector<std::uint64_t>> allocation,
                                   std::vector<std::vector<std::uint64_t>> max)
    : available_(std::move(available)), allocation_(std::move(allocation)),
      max_(std::move(max)), resourceCount_(available_.size()) {}

bool BankersAlgorithm::isSafeState() const {
    std::vector<std::size_t> sequence;
    return isSafeState(sequence);
}

bool BankersAlgorithm::isSafeState(std::vector<std::size_t>& safeSequence) const {
    safeSequence.clear();
    const std::size_t processCount = allocation_.size();
    std::vector<bool> finished(processCount, false);
    std::vector<std::uint64_t> work = available_;

    for (std::size_t count = 0; count < processCount; ++count) {
        bool found = false;
        for (std::size_t p = 0; p < processCount; ++p) {
            if (finished[p]) continue;
            bool canFinish = true;
            for (std::size_t r = 0; r < resourceCount_; ++r) {
                std::uint64_t need = max_[p][r] - allocation_[p][r];
                if (need > work[r]) { canFinish = false; break; }
            }
            if (canFinish) {
                for (std::size_t r = 0; r < resourceCount_; ++r)
                    work[r] += allocation_[p][r];
                finished[p] = true;
                safeSequence.push_back(p);
                found = true;
                break;
            }
        }
        if (!found) return false;
    }
    return true;
}

bool BankersAlgorithm::requestResources(std::size_t process,
                                        const std::vector<std::uint64_t>& request) {
    if (process >= allocation_.size() || request.size() != resourceCount_) return false;
    for (std::size_t r = 0; r < resourceCount_; ++r) {
        std::uint64_t need = max_[process][r] - allocation_[process][r];
        if (request[r] > need || request[r] > available_[r]) return false;
    }
    std::vector<std::uint64_t> oldAvailable = available_;
    std::vector<std::uint64_t> oldAllocation = allocation_[process];

    for (std::size_t r = 0; r < resourceCount_; ++r) {
        available_[r] -= request[r];
        allocation_[process][r] += request[r];
    }

    std::vector<std::size_t> sequence;
    if (isSafeState(sequence)) return true;

    available_ = std::move(oldAvailable);
    allocation_[process] = std::move(oldAllocation);
    return false;
}

} // namespace ossim::deadlock
