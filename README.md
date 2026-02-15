# Thread Pool Producer-Consumer Application

A comprehensive C++ application demonstrating the producer-consumer problem solved using a thread pool pattern.

## Overview

This application showcases:

1. **Thread Pool**: A reusable thread pool that manages a fixed number of worker threads and distributes tasks from a queue
2. **Producer-Consumer Pattern**: Multiple producers generate items and place them in a shared buffer, while consumers retrieve and process items
3. **Thread Synchronization**: Uses mutexes and condition variables for safe concurrent access to shared resources

## Components

### thread_pool.hpp
- **ThreadPool class**: Manages a pool of worker threads
  - Submit tasks from any thread
  - Automatic task queue management
  - Graceful shutdown mechanism
  - Template support for various function types and arguments

### producer_consumer.hpp
- **ThreadSafeBuffer<T>**: A thread-safe queue implementation with configurable size
  - `put()`: Add items (blocks if full)
  - `get()`: Retrieve items (blocks if empty)
  - `try_get()`: Non-blocking retrieval with timeout
  - `size()`: Get current buffer size

- **Producer class**: Generates random items and places them in the buffer
- **Consumer class**: Retrieves items from the buffer and processes them

### main.cpp
Demonstrates the producer-consumer pattern with:
- 2 producers generating 5 items each
- 2 consumers processing the items
- 4 worker threads in the thread pool
- Buffer capacity of 10 items

## Building and Running

### Using CMake (Recommended)
```bash
mkdir build
cd build
cmake ..
make
./thread_pool_app
```

### Using Make
```bash
make
make run
```

### Clean up
```bash
make clean
```

## Key Features

1. **Thread-Safe**: All shared resources are protected by mutexes
2. **Flexible**: ThreadPool can be used with any callable object
3. **Efficient**: Condition variables prevent busy-waiting
4. **Scalable**: Easy to adjust number of threads, producers, and consumers
5. **Robust**: Proper cleanup on shutdown

## How It Works

1. **Thread Pool Creation**: Creates N worker threads that wait for tasks
2. **Producer Tasks**: Submit to thread pool, producers generate items and put them in the buffer
3. **Consumer Tasks**: Submit to thread pool, consumers get items from the buffer
4. **Synchronization**: 
   - Producers block if buffer is full
   - Consumers block if buffer is empty
   - Other condition variables notify threads when blocking state changes
5. **Shutdown**: Waits for all tasks to complete before terminating threads

## Configuration

Edit the `main.cpp` file to modify:
- `num_threads`: Size of the thread pool
- `buffer_size`: Maximum number of items in the buffer
- `num_producers`: Number of producer tasks
- `num_consumers`: Number of consumer tasks
- `items_per_producer`: Items each producer will create

## Example Output

```
====== Thread Pool Producer-Consumer Application ======

Configuration:
  Thread Pool Size: 4
  Buffer Size: 10
  Producers: 2
  Consumers: 2
  Items per Producer: 5

Thread pool created with 4 threads.

Submitting producer tasks...
Submitting consumer tasks...

====== Producer-Consumer Activity ======

[Producer 0] Produced: 234 | Buffer size: 1
[Producer 1] Produced: 567 | Buffer size: 2
[Consumer 0] Consumed: 234 | Buffer size: 1
[Consumer 1] Consumed: 567 | Buffer size: 0
...

====== Execution Complete ======
All producers and consumers have finished their work.
Final buffer size: 0
```

## Requirements

- C++11 or later
- CMake 3.1+ (optional, can use Make instead)
- pthread library (automatically linked)

## Platform Support

- macOS ✓
- Linux ✓
- Windows (with appropriate build tools) ✓
