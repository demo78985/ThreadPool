#include <iostream>
#include <thread>
#include <cmath>
#include <chrono>
#include <ThreadPool/ThreadPool.h>

void sayHello(){
    std::cout << "Hello, World!" << "\t" << std::this_thread::get_id() << std::endl;
}

void printNumber(std::unique_ptr<int> number){
    std::cout << "Your number is: " << *number << "\t" << std::this_thread::get_id() << std::endl;
}

void printMessage(std::string message){
    std::cout << "Message: " << message << "\t" << std::this_thread::get_id() << std::endl;
}

int divideByZero(int a, int b){
    if(b == 0){
        throw std::runtime_error("Division by zero!");
    }

    return a / b;
}

std::pair<double, double> solveQuadratic(double a,double b,double c){

    double D = pow(b,2) - 4 * a * c;
    double x1 = (-b + pow(D, 0.5)) / (2 * a), x2 = (-b - pow(D, 0.5)) / (2 * a);

    return {x1, x2};
}

void calculateFactorial(){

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
    std::string message = "Hello from ThreadPool";
    auto start = std::chrono::steady_clock::now();
    {
        ThreadPool pool(threadCount);

        auto number = std::make_unique<int>(42);

        auto result1 = pool.enqueue(sayHello);
        auto result2 = pool.enqueue(solveQuadratic, 2, -5, 3);
        pool.enqueue(calculateFactorial);
        auto result3 = pool.enqueue(printMessage, message);
        auto result4 = pool.enqueue(printNumber, std::move(number));
        auto resultWithError = pool.enqueue(divideByZero, 10, 0);
        try {
            resultWithError.get();
        }
        catch(const std::exception& e){
            std::cerr << e.what() << std::endl;
        }
        auto [x1, x2] = result2.get();
        result1.get();
        result3.get();
        result4.get();
        auto resultAfterError = pool.enqueue([](){
            return 67;
        });

        std::cout << resultAfterError.get() << std::endl;
        std::cout << "x1 = " << x1 << "\tx2 = " << x2 << "\t" << std::this_thread::get_id() << std::endl;
    }


    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end-start);

    std::cout<<"Execution time: " << duration.count() <<" ms" << std::endl;

    return 0;
}