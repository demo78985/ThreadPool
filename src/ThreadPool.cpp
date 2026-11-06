#include <ThreadPool/ThreadPool.h>

ThreadPool::ThreadPool(std::size_t threadCount) {
    for (std::size_t i = 0; i < threadCount; ++i){
        m_workers.push_back(std::thread([this](){

            while(true){
                std::function<void()> task;
                {
                    std::unique_lock lock(m_mutex);

                    m_condition.wait(lock, [this]() {
                        return m_stop || !m_tasks.empty();
                    });

                    if(m_stop && m_tasks.empty()) return;

                    task = std::move(m_tasks.front());
                    m_tasks.pop();
                }
                task();
            }
        }));
    }
}

ThreadPool::~ThreadPool() {
    {
        std::lock_guard lock(m_mutex);
        m_stop = true;
    }
    m_condition.notify_all();

    for(auto& worker : m_workers){
        if(worker.joinable()) {
            worker.join();
        }
    }
}