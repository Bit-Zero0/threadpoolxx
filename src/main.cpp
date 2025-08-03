#include <iostream>
#include <chrono>
#include "ThreadPool.h"

// 一个简单的函数，用于测试
void print_message(const std::string& message) {
    std::cout << "Task says: " << message << " on thread " << std::this_thread::get_id() << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
}

// 一个返回值的函数
int add(int a, int b) {
    std::cout << "Task 'add' running on thread " << std::this_thread::get_id() << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(1));
    return a + b;
}

int main() {
    // 创建一个包含4个线程的线程池
    ThreadPool pool(4);
    std::cout << "ThreadPool with 4 workers created." << std::endl;

    // 提交多个任务
    pool.submit(print_message, "Hello from task 1");
    pool.submit(print_message, "Hello from task 2");
    
    // 提交一个lambda表达式
    pool.submit([]() {
        std::cout << "Task lambda running on thread " << std::this_thread::get_id() << std::endl;
    });

    // 提交带返回值的任务，并获取 future
    auto future_result = pool.submit(add, 5, 10);

    std::cout << "All tasks submitted." << std::endl;

    // 等待带返回值任务的结果
    // future.get() 会阻塞，直到任务完成并返回结果
    int result = future_result.get();
    std::cout << "Result of add(5, 10) is: " << result << std::endl;

    std::cout << "Main thread is waiting for pool to shut down." << std::endl;
    // 当 main 函数结束时，pool 的析构函数会被调用，它会等待所有任务完成。
    return 0;
}
