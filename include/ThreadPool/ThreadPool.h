#pragma once

#include <cstddef>
#include <condition_variable>
#include <functional>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

class ThreadPool{
public:
    explicit ThreadPool(std::size_t threadCount);

    ~ThreadPool();

    template<typename Function>
    void enqueue(Function&& task);

private:
    std::vector<std::thread> m_workers;
    std::queue<std::function<void()>> m_tasks;

    std::mutex m_mutex;
    std::condition_variable m_condition;

    bool m_stop = false;
};