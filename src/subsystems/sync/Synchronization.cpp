#include "subsystems/sync/Synchronization.hpp"

namespace ossim::sync {

CountingSemaphore::CountingSemaphore(int count) : count_(count) {}
void CountingSemaphore::wait() { std::unique_lock<std::mutex> lock(mutex_); cv_.wait(lock,[&]{return count_>0;}); --count_; }
void CountingSemaphore::signal() { {std::lock_guard<std::mutex> lock(mutex_); ++count_;} cv_.notify_one(); }
void SpinLock::lock() noexcept { bool expected=false; while(!flag_.compare_exchange_weak(expected,true,std::memory_order_acquire)) expected=false; }
void SpinLock::unlock() noexcept { flag_.store(false,std::memory_order_release); }
void Monitor::wait() { std::unique_lock<std::mutex> lock(mutex_); cv_.wait(lock); }
void Monitor::notify() { cv_.notify_one(); }
void Monitor::notifyAll() { cv_.notify_all(); }

} // namespace ossim::sync
