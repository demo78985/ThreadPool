#include <iostream>
#include <ThreadPool/ThreadPool.h>

int main(){
    std::size_t threadCount;
    std::cout << "Enter workflow thread count: ";
    std::cin >> threadCount;
    ThreadPool pool(threadCount);

    return 0;
}