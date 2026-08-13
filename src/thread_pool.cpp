#include "thread_pool.h"

ThreadPool::ThreadPool(size_t num_threads) : stop(false) {
    for (size_t i = 0; i < num_threads; ++i) {
        workers.emplace_back([this] {
            while (true) {
                std::pair<std::function<void(int)>, int> task;
                {
                    std::unique_lock<std::mutex> lock(this->queue_mutex);
                    this->condition.wait(lock, [this] {
                        return this->stop.load() || !this->tasks.empty();
                    });

                    if (this->stop.load() && this->tasks.empty()) {
                        return;
                    }

                    task = std::move(this->tasks.front());
                    this->tasks.pop();
                }
                
                // Execute task outside the lock
                task.first(task.second);
            }
        });
    }
}

ThreadPool::~ThreadPool() {
    this->stop.store(true);
    this->condition.notify_all();
    for (std::thread &worker : workers) {
        if (worker.joinable()) {
            worker.join();
        }
    }
}

void ThreadPool::enqueue(std::function<void(int)> task, int fd) {
    {
        std::unique_lock<std::mutex> lock(queue_mutex);
        tasks.emplace(std::move(task), fd);
    }
    condition.notify_one();
}
