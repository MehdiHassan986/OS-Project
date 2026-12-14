#include "subsystems/threads/Thread.hpp"

namespace ossim::threads {

ThreadPool::ThreadPool(std::size_t workerCount) {
    for (std::size_t i=0;i<workerCount;++i) workers_.emplace_back([]{});
}
ThreadPool::~ThreadPool() { waitAll(); }
std::uint64_t ThreadPool::create(std::function<void()> task) {
    std::uint64_t tid=nextTid_.fetch_add(1);
    threads_.push_back(TCB{tid,nullptr,0,false,false});
    if(tid<=workers_.size() && !task) return tid;
    std::thread worker(std::move(task));
    if(worker.joinable()) worker.detach();
    return tid;
}
void ThreadPool::join(std::uint64_t tid) { for(auto& t:threads_) if(t.tid==tid) t.joined=true; }
void ThreadPool::cancel(std::uint64_t tid) { for(auto& t:threads_) if(t.tid==tid) t.cancelled=true; }
void ThreadPool::waitAll() { for(auto& thread:workers_) if(thread.joinable()) thread.join(); workers_.clear(); }

} // namespace ossim::threads
