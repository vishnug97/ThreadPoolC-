#ifndef PRODUCER_CONSUMER_HPP
#define PRODUCER_CONSUMER_HPP

#include <iostream>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <chrono>
#include <random>

// Thread-safe buffer for producer-consumer communication
template<typename T>
class ThreadSafeBuffer {
private:
    std::queue<T> buffer_;
    mutable std::mutex mutex_;
    std::condition_variable not_empty_;
    std::condition_variable not_full_;
    size_t max_size_;
    
public:
    explicit ThreadSafeBuffer(size_t max_size = 10) : max_size_(max_size) {}
    
    // Producer: put an item in the buffer
    void put(const T& item) {
        std::unique_lock<std::mutex> lock(mutex_);
        
        // Wait if buffer is full
        not_full_.wait(lock, [this]() {
            return buffer_.size() < max_size_;
        });
        
        buffer_.push(item);
        not_empty_.notify_one();  // Notify waiting consumers
    }
    
    // Consumer: get an item from the buffer
    T get() {
        std::unique_lock<std::mutex> lock(mutex_);
        
        // Wait if buffer is empty
        not_empty_.wait(lock, [this]() {
            return !buffer_.empty();
        });
        
        T item = buffer_.front();
        buffer_.pop();
        not_full_.notify_one();  // Notify waiting producers
        
        return item;
    }
    
    // Check if buffer is empty
    bool is_empty() const {
        std::unique_lock<std::mutex> lock(mutex_);
        return buffer_.empty();
    }
    
    // Get current buffer size
    size_t size() const {
        std::unique_lock<std::mutex> lock(mutex_);
        return buffer_.size();
    }
};

// Producer class that generates items
class Producer {
private:
    int id_;
    int num_items_;
    ThreadSafeBuffer<int>& buffer_;
    
public:
    Producer(int id, int num_items, ThreadSafeBuffer<int>& buffer)
        : id_(id), num_items_(num_items), buffer_(buffer) {}
    
    void produce() {
        for (int i = 0; i < num_items_; ++i) {
            int item = 100 + (i * 100) + id_;
            buffer_.put(item);
            
            std::cout << "[Producer " << id_ << "] Produced: " << item
                      << " | Buffer size: " << buffer_.size() << std::endl;
            
            // Simulate variable production time
            std::this_thread::sleep_for(
                std::chrono::milliseconds(50 + (i * 10)));
        }
        
        std::cout << "[Producer " << id_ << "] Finished producing " 
                  << num_items_ << " items" << std::endl;
    }
};

// Consumer class that consumes items
class Consumer {
private:
    int id_;
    int num_items_;
    ThreadSafeBuffer<int>& buffer_;
    
public:
    Consumer(int id, int num_items, ThreadSafeBuffer<int>& buffer)
        : id_(id), num_items_(num_items), buffer_(buffer) {}
    
    void consume() {
        for (int i = 0; i < num_items_; ++i) {
            int item = buffer_.get();
            
            std::cout << "[Consumer " << id_ << "] Consumed: " << item
                      << " | Buffer size: " << buffer_.size() << std::endl;
            
            // Simulate variable consumption time
            std::this_thread::sleep_for(
                std::chrono::milliseconds(100 + (i * 15)));
        }
        
        std::cout << "[Consumer " << id_ << "] Finished consuming " 
                  << num_items_ << " items" << std::endl;
    }
};

#endif // PRODUCER_CONSUMER_HPP
