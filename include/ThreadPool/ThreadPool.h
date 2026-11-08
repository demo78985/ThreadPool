#pragma once

#include <cstddef>
#include <condition_variable>
#include <functional>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>
#include <stdexcept>
#include <utility>

class ThreadPool{
public:
    explicit ThreadPool(std::size_t threadCount);

    ~ThreadPool();

    template<typename Function>
    void enqueue(Function&& task){
        {
            std::lock_guard lock(m_mutex);
            if(m_stop) {
                throw std::runtime_error("Error: attempt to add a task during the completion phase");
            }

            m_tasks.emplace(std::forward<Function>(task));
        }

        m_condition.notify_one();
    }

private:
    std::vector<std::thread> m_workers;
    std::queue<std::function<void()>> m_tasks;

    std::mutex m_mutex;
    std::condition_variable m_condition;

    bool m_stop = false;
};