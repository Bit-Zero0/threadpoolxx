#pragma once

#include <future>
#include <functional>
#include <vector>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <thread>
class ThreadPool{
private:
	void worker_loop();
	std::vector<std::thread> _workers;
	std::queue<std::function<void()>> _tasks;
	std::mutex _queue_mutex;
	std::condition_variable _condition;
	std::atomic<bool> _stop_flag; 

public:
	explicit ThreadPool(size_t numThreads = std::thread::hardware_concurrency());

	~ThreadPool();

	template<typename F , typename... Args>
	auto submit(F&& f , Args&&... args) -> std::future<decltype(f(args...))>
	{
		using return_type = decltype(f(args...));
		
		auto task = std::make_shared<std::packaged_task<return_type()>>(
			std::bind(std::forward<F>(f) , std::forward<Args>(args)...));

		std::future<return_type> res = task->get_future();

		{
			std::unique_lock<std::mutex> lock(_queue_mutex);
			if(_stop_flag)
			{
				throw std::runtime_error("submit on stopped ThreadPool");
			}

			_tasks.emplace([task](){
				(*task)();	
			});
		}

		_condition.notify_one();
		return res;

	}
	
	ThreadPool(const ThreadPool&) = delete;
	ThreadPool(ThreadPool&&) = delete;
	ThreadPool& operator=(const ThreadPool&) = delete;
	ThreadPool& operator=(ThreadPool&&) = delete;
};
