#pragma once

#include <iostream>
#include <cstddef>
#include <condition_variable>
#include <functional>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>
#include <stdexcept>
#include <utility>
#include <future>
#include <memory>
#include <type_traits>

class ThreadPool{
public:
    explicit ThreadPool(std::size_t threadCount);

    ~ThreadPool();

    template<typename Function, typename... Args>
    std::future<std::invoke_result_t<Function, Args...>> enqueue(Function&& task, Args&&... args){
        using Result = std::invoke_result_t<Function, Args...>;
        auto packagedTask = std::make_shared<std::packaged_task<Result()>>(
                [fn = std::forward<Function>(task), ...capturedArgs = std::forward<Args>(args)]() mutable -> Result{
                    return std::invoke(std::move(fn), std::move(capturedArgs)...);
                }
        );

        std::future<Result> result = packagedTask->get_future();
        {
            std::lock_guard lock(m_mutex);
            if(m_stop) {
                throw std::runtime_error("Error: attempt to add a task during the completion phase");
            }


            m_tasks.emplace([packagedTask](){
                (*packagedTask)();
            });
        }

        m_condition.notify_one();
        return result;
    }

private:
    std::vector<std::thread> m_workers;
    std::queue<std::function<void()>> m_tasks;

    std::mutex m_mutex;
    std::condition_variable m_condition;

    bool m_stop = false;
};