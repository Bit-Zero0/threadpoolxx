#include "ThreadPool.h"

ThreadPool::ThreadPool(size_t numThreads)
	: _stop_flag(false)
{
	_workers.reserve(numThreads);
	for(int i = 0 ; i < numThreads ; i++)
	{
		_workers.emplace_back([this]{
			this->worker_loop();
		});
	}
}



ThreadPool::~ThreadPool(){
	{
		std::lock_guard<std::mutex> lock(this->_queue_mutex);
		_stop_flag = true;
	}

	_condition.notify_all();
	for(std::thread& worker : _workers)
	{
		worker.join();
	}
}

void ThreadPool::worker_loop(){
	while(true){
		std::function<void()> task;

		{
			std::unique_lock<std::mutex> lock(_queue_mutex);
			_condition.wait(lock , [this]{
				return _stop_flag || !this->_tasks.empty();}
			);

			if(this->_stop_flag && this->_tasks.empty()){
				return;
			}

			task = std::move(this->_tasks.front());
			_tasks.pop();

		}

		task();

	}

}

