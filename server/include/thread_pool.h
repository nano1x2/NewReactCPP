#pragma once
#include <vector>
#include <thread>
#include <mutex>
#include <queue>
#include <condition_variable>
#include <functional>
#include <atomic>

class ThreadPool {
    public:
      explicit ThreadPool(size_t numThreads);
        ~ThreadPool();

        void enqueue(std::function<void()> task);
    
    private:
        std::vector<std::thread> workers;
        std::queue<std::function<void()>> tasks;

        std::mutex queue_mutex;
        std::condition_variable condition;
        std::atomic<bool> stop;
};