#include <iostream>
#include <thread>
#include <cmath>
#include <chrono>
#include <ThreadPool/ThreadPool.h>

void sayHello(){
    std::this_thread::sleep_for(std::chrono::seconds(2));
    std::cout << "Hello, World!" << "\t" << std::this_thread::get_id() << std::endl;
}

void solveQuadratic(){
    std::this_thread::sleep_for(std::chrono::seconds(2));
    double a = 2, b = -5, c = 2;
    double D = pow(b,2) - 4 * a * c;
    double x1 = (-b + pow(D, 0.5)) / (2 * a), x2 = (-b - pow(D, 0.5)) / (2 * a);

    std::cout << x1 << "\t" << x2 << "\t" << std::this_thread::get_id() << std::endl;
}

void calculateFactorial(){
    std::this_thread::sleep_for(std::chrono::seconds(3));
    const int number = 10;
    unsigned long long result = 1;

    for(int i = 1; i <= number; ++i){
        result *= i;
    }

    std::cout << result << "\t" << std::this_thread::get_id() << std::endl;
}

int main(){
    std::size_t threadCount;
    std::cout << "Enter workflow thread count: ";
    std::cin >> threadCount;
    auto start = std::chrono::steady_clock::now();
    {
        ThreadPool pool(threadCount);

        auto result = pool.enqueue([](){
            return 42;
        });

        pool.enqueue(sayHello);
        pool.enqueue(solveQuadratic);
        pool.enqueue(calculateFactorial);

        std::cout << "Result: " << result.get() << std::endl;
    }


    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end-start);

    std::cout<<"Execution time: " << duration.count() <<" ms" << std::endl;

    return 0;
}