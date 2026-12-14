#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace ossim::deadlock {

class BankersAlgorithm {
public:
    BankersAlgorithm(std::vector<std::uint64_t> available,
                     std::vector<std::vector<std::uint64_t>> allocation,
                     std::vector<std::vector<std::uint64_t>> max);

    [[nodiscard]] bool isSafeState() const;
    [[nodiscard]] bool isSafeState(std::vector<std::size_t>& safeSequence) const;
    [[nodiscard]] bool requestResources(std::size_t process,
                                        const std::vector<std::uint64_t>& request);

private:
    std::vector<std::uint64_t> available_;
    std::vector<std::vector<std::uint64_t>> allocation_;
    std::vector<std::vector<std::uint64_t>> max_;
    std::size_t resourceCount_;
};

} // namespace ossim::deadlock
