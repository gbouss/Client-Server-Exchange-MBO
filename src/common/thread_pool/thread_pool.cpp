#include "common/thread_pool/thread_pool.h"

thread_pool::thread_pool(size_t num_threads) : stop(false) {
    for (size_t i = 0; i < num_threads; ++i) {
        workers.emplace_back([this]() { this->worker_thread(); });
    }
}

thread_pool::~thread_pool() {
    shutdown();
    for (auto& worker : workers) {
        if (worker.joinable()) worker.join();
    }
}

void thread_pool::enqueue(std::function<void()> task) {
    {
        std::lock_guard<std::mutex> lock(queue_mutex);
        tasks.push(std::move(task));
    }
    condition.notify_one();
}

void thread_pool::shutdown() {
    stop = true;
    condition.notify_all();
}

void thread_pool::worker_thread() {
    while (!stop) {
        std::function<void()> task;
        {
            std::unique_lock<std::mutex> lock(queue_mutex);
            condition.wait(lock, [this] { return stop || !tasks.empty(); });
            if (stop && tasks.empty()) return;
            task = std::move(tasks.front());
            tasks.pop();
        }
        task();
    }
}
