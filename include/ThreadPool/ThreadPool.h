#pragma once

#include <cstddef>

class ThreadPool{
public:
    explicit ThreadPool(std::size_t threadCount);

    ~ThreadPool();

    template<typename Function>
    void enqueue(Function&& task);

private:

};