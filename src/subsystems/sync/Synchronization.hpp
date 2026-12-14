#pragma once

#include <atomic>
#include <cstddef>
#include <condition_variable>
#include <mutex>
#include <queue>

namespace ossim::sync {

class CountingSemaphore {
public:
    explicit CountingSemaphore(int count); 
    void wait(); 
    void signal(); 
private:
    std::mutex mutex_; 
    std::condition_variable cv_; 
    int count_; 
};

class SpinLock {
public:
    void lock() noexcept; 
    void unlock() noexcept; 
private:
    std::atomic<bool> flag_{false}; 
};

class Monitor {
public:
    void wait(); 
    void notify(); 
    void notifyAll(); 
private:
    std::mutex mutex_; 
    std::condition_variable cv_; 
};

} // namespace ossim::sync
