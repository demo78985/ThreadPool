#include <iostream>
#include <thread>
#include <cmath>
#include <chrono>
#include <ThreadPool/ThreadPool.h>

int multiply(int a, int b){
    return a * b;
}

int main(){
    std::size_t threadCount;
    std::cout << "Enter workflow thread count: ";
    std::cin >> threadCount;

    auto start = std::chrono::steady_clock::now();
    {
        ThreadPool pool(threadCount);
        auto function = &multiply;

        auto result = pool.enqueue(function, 2, 6);

        std::cout << "Result of References to fucntion:\t" << result.get() << std::endl;
    }



    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end-start);

    std::cout<<"Execution time: " << duration.count() <<" ms" << std::endl;

    return 0;
}