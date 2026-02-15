#ifndef THREAD_POOL_HPP
#define THREAD_POOL_HPP

#include <iostream>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <vector>
#include <memory>

class ThreadPool {
private:
    class Worker {
    public:
        Worker(ThreadPool& pool) : pool_(pool) {}
        
        void operator()() {
            std::function<void()> task;
            
            while (true) {
                {
                    std::unique_lock<std::mutex> lock(pool_.queue_mutex_);
                    
                    // Wait until there is a task in the queue or shutdown signal
                    pool_.condition_.wait(lock, [this]() {
                        return !pool_.tasks_.empty() || pool_.shutdown_;
                    });
                    
                    // Exit if shutdown and queue is empty
                    if (pool_.shutdown_ && pool_.tasks_.empty()) {
                        return;
                    }
                    
                    // Get task from queue
                    if (!pool_.tasks_.empty()) {
                        task = pool_.tasks_.front();
                        pool_.tasks_.pop();
                    } else {
                        continue;
                    }
                }
                
                // Execute the task outside the lock
                if (task) {
                    task();
                }
            }
        }
        
    private:
        ThreadPool& pool_;
    };
    
public:
    explicit ThreadPool(size_t num_threads = 4)
        : num_threads_(num_threads), shutdown_(false) {
        
        if (num_threads_ == 0) {
            num_threads_ = 1;  // Ensure at least one thread
        }
        
        // Create and launch worker threads
        for (size_t i = 0; i < num_threads_; ++i) {
            threads_.push_back(std::thread(Worker(*this)));
        }
    }
    
    // Destructor - gracefully shutdown the thread pool
    ~ThreadPool() {
        shutdown();
    }
    
    // Submit a task to the thread pool
    template<typename Func, typename... Args>
    void submit(Func&& func, Args&&... args) {
        {
            std::unique_lock<std::mutex> lock(queue_mutex_);
            
            if (shutdown_) {
                throw std::runtime_error("ThreadPool has been shut down");
            }
            
            // Bind the function with its arguments and push to queue
            auto task = std::bind(std::forward<Func>(func), std::forward<Args>(args)...);
            tasks_.push(task);
        }
        
        // Notify one waiting thread
        condition_.notify_one();
    }
    
    // Get the number of threads in the pool
    size_t get_num_threads() const {
        return num_threads_;
    }
    
    // Get current queue size
    size_t get_queue_size() const {
        std::unique_lock<std::mutex> lock(queue_mutex_);
        return tasks_.size();
    }
    
    // Shutdown the thread pool
    void shutdown() {
        {
            std::unique_lock<std::mutex> lock(queue_mutex_);
            shutdown_ = true;
        }
        
        // Notify all threads to wake up and exit
        condition_.notify_all();
        
        // Wait for all threads to finish
        for (auto& thread : threads_) {
            if (thread.joinable()) {
                thread.join();
            }
        }
    }
    
private:
    std::vector<std::thread> threads_;
    std::queue<std::function<void()>> tasks_;
    mutable std::mutex queue_mutex_;
    std::condition_variable condition_;
    size_t num_threads_;
    bool shutdown_;
};

#endif // THREAD_POOL_HPP
