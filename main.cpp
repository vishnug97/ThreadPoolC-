#include "thread_pool.hpp"
#include "producer_consumer.hpp"
#include <iostream>
#include <vector>

int main() {
    std::cout << "====== Thread Pool Producer-Consumer Application ======\n" << std::endl;
    
    // Configuration
    const size_t num_threads = 4;           // Thread pool size
    const size_t buffer_size = 10;          // Buffer capacity
    const int num_producers = 1;            // Number of producers
    const int num_consumers = 1;            // Number of consumers
    const int items_per_producer = 5;       // Items each producer will produce
    
    std::cout << "Configuration:" << std::endl;
    std::cout << "  Thread Pool Size: " << num_threads << std::endl;
    std::cout << "  Buffer Size: " << buffer_size << std::endl;
    std::cout << "  Producers: " << num_producers << std::endl;
    std::cout << "  Consumers: " << num_consumers << std::endl;
    std::cout << "  Items per Producer: " << items_per_producer << "\n" << std::endl;
    
    // Create shared buffer
    ThreadSafeBuffer<int> shared_buffer(buffer_size);
    
    // Create thread pool
    ThreadPool pool(num_threads);
    
    std::cout << "Thread pool created with " << pool.get_num_threads() << " threads.\n" << std::endl;
    
    // Submit producer tasks
    std::cout << "Submitting producer tasks..." << std::endl;
    for (int i = 0; i < num_producers; ++i) {
        Producer* producer = new Producer(i, items_per_producer, shared_buffer);
        pool.submit([producer]() {
            producer->produce();
            delete producer;
        });
    }
    
    // Submit consumer tasks
    std::cout << "Submitting consumer tasks...\n" << std::endl;
    for (int i = 0; i < num_consumers; ++i) {
        int items_to_consume = (items_per_producer * num_producers) / num_consumers;
        Consumer* consumer = new Consumer(i, items_to_consume, shared_buffer);
        pool.submit([consumer]() {
            consumer->consume();
            delete consumer;
        });
    }
    
    // Wait for all tasks to complete
    std::cout << "====== Producer-Consumer Activity ======\n" << std::endl;
    
    // Shutdown the thread pool (blocks until all tasks are complete)
    std::cout << "\nWaiting for all tasks to complete...\n" << std::endl;
    pool.shutdown();
    
    std::cout << "\n====== Execution Complete ======" << std::endl;
    std::cout << "All producers and consumers have finished their work." << std::endl;
    std::cout << "Final buffer size: " << shared_buffer.size() << std::endl;
    
    return 0;
}
