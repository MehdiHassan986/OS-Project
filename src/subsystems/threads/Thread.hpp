#pragma once

#include "core/PCB.hpp"
#include <atomic>
#include <functional>
#include <memory>
#include <thread>
#include <vector>

namespace ossim::threads {

enum class ThreadModel { MANY_TO_ONE, ONE_TO_ONE, MANY_TO_MANY };

struct TCB {
    std::uint64_t tid{};
    std::shared_ptr<PCB> parent;
    std::uint64_t stackPointer{};
    bool cancelled{false};
    bool joined{false};
};

class ThreadPool {
public:
    explicit ThreadPool(std::size_t workerCount);
    ~ThreadPool();
    std::uint64_t create(std::function<void()> task);
    void join(std::uint64_t tid);
    void cancel(std::uint64_t tid);
    void waitAll();
private:
    std::vector<std::thread> workers_; 
    std::vector<TCB> threads_; 
    std::atomic<std::uint64_t> nextTid_{1}; 
};

} // namespace ossim::threads
