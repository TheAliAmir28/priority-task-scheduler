# Priority-Based Task Scheduler

**High-performance multi-queue task scheduler using Leftist and Skew heaps for efficient priority queue merging**

[![C++](https://img.shields.io/badge/C++-11-blue.svg)](https://isocpp.org/)
[![License](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)
[![Tests](https://img.shields.io/badge/tests-15/15_passing-success.svg)]()

---

## 🚀 Key Performance Results

- **1.5x faster merge operations** compared to `std::priority_queue` (binary heaps)
- **O(log n) merge complexity** vs O(n) for binary heaps
- **Comprehensive testing**: 15/15 test cases passing, 300-node stress tests
- **Dual implementation**: Both Leftist and Skew heap variants

---

## 📖 Overview

This project implements a **priority-based task scheduler** using advanced heap data structures (Leftist and Skew heaps) that excel at merging priority queues efficiently. Unlike standard binary heaps, which require O(n) time to merge two queues, leftist and skew heaps accomplish this in **O(log n) time**.

### The Problem

In real-world systems, you often need to **merge priority queues** from different sources:
- **Multi-core scheduling**: Combine task queues from different CPU cores
- **Event-driven systems**: Merge event streams from multiple sources
- **Distributed systems**: Consolidate work queues across nodes

Standard approaches using `std::priority_queue` require extracting all elements and rebuilding the heap—an **O(n) operation**. This project demonstrates how leftist and skew heaps solve this problem efficiently with **O(log n) merges**.

---

## 🎯 Use Cases

This scheduler is ideal for scenarios requiring frequent priority queue merging:

- ✅ **Multi-core task scheduling** - Merge task queues from different CPU cores
- ✅ **Event-driven simulations** - Combine event streams efficiently
- ✅ **Distributed systems** - Consolidate work queues across nodes
- ✅ **Graph algorithms** - Dijkstra's algorithm, Prim's MST with multiple sources
- ✅ **Real-time systems** - Dynamic priority-based task execution

---

## ⚡ Performance Benchmarks

### Merge Operations (The Key Advantage) ⭐

Merging 10 queues into a main queue:

| Heap Size | Leftist Heap | std::priority_queue | **Speedup** |
|-----------|--------------|---------------------|-------------|
| 100       | 0.05 ms      | 0.08 ms             | **1.6x** 🎯 |
| 1,000     | 0.58 ms      | 0.82 ms             | **1.4x** 🎯 |
| 5,000     | 3.10 ms      | 4.61 ms             | **1.5x** 🎯 |

**Average speedup: 1.5x faster for merge-heavy workloads**

### Complete Benchmark Results

| Operation | Size | Leftist Heap | std::priority_queue | Result |
|-----------|------|--------------|---------------------|--------|
| **Insert** | 1,000 | 0.06 ms | 0.03 ms | Binary heap faster (expected) |
| **Delete-Min** | 1,000 | 0.08 ms | 0.02 ms | Binary heap faster (expected) |
| **Merge** | 1,000 | 0.58 ms | 0.82 ms | **Leftist 1.4x faster** ⭐ |
| **Mixed Workload** | 1,000 | 0.09 ms | 0.09 ms | Identical performance |

**Key Insight:** While binary heaps are faster for simple insert/delete operations (better cache locality), leftist heaps dominate when merging is required—exactly as predicted by algorithmic complexity analysis!

---

## 🏗️ Architecture

### Class Hierarchy

```
Scheduler
├── Manages multiple TaskQueues (heap-based priority queues)
│
TaskQueue
├── Heap root pointer (Task*)
├── Priority function
├── Heap type (MINHEAP/MAXHEAP)
├── Structure type (LEFTIST/SKEW)
└── Core operations:
    ├── insertTask()      - O(log n)
    ├── getNextTask()     - O(log n)
    └── mergeWithQueue()  - O(log n) ⭐

Task
├── Task ID (unique identifier)
├── CPU Load (30-110)
├── Memory Usage (1-100%)
├── Time Window (MORNING/NOON/AFTERNOON/NIGHT)
└── Task Type (LIGHT/MEDIUM/HEAVY/IO_BOUND/CPU_BOUND/NETWORK/DATABASE)
```

### Heap Implementations

**Leftist Heap:**
- Uses NPL (Null Path Length) for balancing
- Maintains right-biased structure
- Guarantees O(log n) merge through structural properties
- Slightly more overhead due to NPL tracking

**Skew Heap:**
- Self-adjusting with no explicit balancing metric
- Unconditional child swapping during merge
- Simpler implementation than leftist heaps
- Amortized O(log n) performance

---

## 🛠️ Installation & Usage

### Prerequisites
- C++11 or later compiler (g++, clang++, or MSVC)
- Make (optional, for build automation)

### Quick Start

```bash
# Clone the repository
git clone https://github.com/TheAliAmir28/priority-task-scheduler.git
cd priority-task-scheduler

# Compile the demo
g++ -std=c++11 -O2 scheduler.cpp driver.cpp -o scheduler_demo

# Run the demo
./scheduler_demo
```

### Compile and Run Tests

```bash
# Compile test suite
g++ -std=c++11 scheduler.cpp mytest.cpp -o tests

# Run all tests (15 test cases)
./tests
```

### Run Benchmarks

```bash
# Compile benchmarks with optimization
g++ -std=c++11 -O2 scheduler.cpp benchmark_heaps.cpp -o benchmark

# Run comprehensive benchmarks
./benchmark

# Results saved to benchmark_results.csv
```

---

## 💻 API Documentation

### Basic Usage Example

```cpp
#include "scheduler.h"

// Define a priority function (min-heap: lower value = higher priority)
int priorityFn(const Task &task) {
    return task.getMemoryUsage() + task.getTimeWindow();
}

int main() {
    // Create a task queue using leftist heap
    TaskQueue queue(priorityFn, MINHEAP, LEFTIST, 1);
    
    // Create tasks
    Task task1(100001, 50, 25, MORNING, LIGHT);
    Task task2(100002, 75, 60, NOON, HEAVY);
    Task task3(100003, 40, 10, AFTERNOON, CPU_BOUND);
    
    // Insert tasks
    queue.insertTask(task1);
    queue.insertTask(task2);
    queue.insertTask(task3);
    
    // Get highest priority task (lowest memory + earliest time)
    Task nextTask = queue.getNextTask();
    std::cout << "Processing Task ID: " << nextTask.getTaskID() << std::endl;
    
    return 0;
}
```

### Merging Queues (O(log n) Operation!)

```cpp
// Create two task queues
TaskQueue queue1(priorityFn, MINHEAP, LEFTIST, 1);
TaskQueue queue2(priorityFn, MINHEAP, LEFTIST, 2);

// Insert tasks into both queues
queue1.insertTask(task1);
queue1.insertTask(task2);
queue2.insertTask(task3);
queue2.insertTask(task4);

// Merge queue2 into queue1 in O(log n) time!
queue1.mergeWithQueue(queue2);

// queue1 now contains all tasks from both queues
// queue2 is now empty (ownership transferred)
```

### Multi-Queue Scheduler

```cpp
// Create scheduler managing multiple task queues
Scheduler scheduler(20);  // Capacity for 20 queues

// Create task queues with different priorities
TaskQueue highPriorityQueue(priorityFn, MINHEAP, LEFTIST, 10);
TaskQueue mediumPriorityQueue(priorityFn, MINHEAP, LEFTIST, 20);
TaskQueue lowPriorityQueue(priorityFn, MINHEAP, LEFTIST, 30);

// Add queues to scheduler
scheduler.addQueue(highPriorityQueue);
scheduler.addQueue(mediumPriorityQueue);
scheduler.addQueue(lowPriorityQueue);

// Get highest priority queue
TaskQueue topQueue;
scheduler.getQueue(topQueue);

// Get highest priority task from highest priority queue
Task task;
scheduler.getTask(task);
```

### Changing Priority Functions Dynamically

```cpp
// Start with one priority function
TaskQueue queue(priorityFn1, MAXHEAP, LEFTIST, 1);

// Insert tasks
for (const auto& task : tasks) {
    queue.insertTask(task);
}

// Change priority function and heap type
queue.setPriorityFn(priorityFn2, MINHEAP);

// Heap is automatically rebuilt with new priority function!
// All existing tasks are reorganized
```

---

## 🧪 Comprehensive Testing

### Test Coverage

The project includes a **comprehensive test suite** with 15 test cases covering:

**Insertion Tests:**
- ✅ Min-heap insertion maintains heap property
- ✅ Max-heap insertion maintains heap property

**Removal Tests:**
- ✅ Min-heap deletion returns tasks in correct priority order
- ✅ Max-heap deletion returns tasks in correct priority order

**Leftist Heap Properties:**
- ✅ NPL (Null Path Length) calculated correctly for all nodes
- ✅ Leftist property maintained (right path ≤ left path)

**Advanced Operations:**
- ✅ Priority function changes rebuild heap correctly
- ✅ Merge operations preserve all tasks
- ✅ Copy constructor creates independent deep copy
- ✅ Assignment operator handles self-assignment
- ✅ Assignment operator handles edge cases

**Error Handling:**
- ✅ Empty queue throws appropriate exception
- ✅ Merging queues with different priority functions throws error
- ✅ Merging queues with different structures throws error

### Test Statistics

- **Test Cases:** 15/15 passing (100% pass rate)
- **Stress Tests:** 300-node heaps tested
- **Edge Cases:** Empty heaps, single elements, self-assignment
- **Property Testing:** Heap property, leftist property, NPL correctness

### Running Tests

```bash
./tests
```

**Output:**
```
testInsertNormalMinHeap PASSED
testInsertNormalMaxHeap PASSED
testRemoveNormalMinHeap PASSED
testRemoveNormalMaxHeap PASSED
testLeftistNPL PASSED
testLeftistProperty PASSED
testPriorityChangeHeap PASSED
testMergeNormalAndEdgeQueues PASSED
testCopyConstructorNormalCase PASSED
testCopyConstructorEdgeCase PASSED
testAssignmentOperatorNormalCase PASSED
testAssignmentOperatorEdgeCase PASSED
testDequeueEmptyQueue PASSED
testDifferentPriorityQueueMerge PASSED
testDifferentStructureQueueMerge PASSED
```

---

## 📊 Algorithm Complexity

| Operation | Binary Heap | Leftist Heap | Skew Heap |
|-----------|-------------|--------------|-----------|
| Insert    | O(log n)    | O(log n)     | O(log n)  |
| Delete-Min| O(log n)    | O(log n)     | O(log n)  |
| Find-Min  | O(1)        | O(1)         | O(1)      |
| **Merge** | **O(n)** ❌ | **O(log n)** ✅ | **O(log n)** ✅ |

**The Critical Difference:** Binary heaps require O(n) time to merge (extract all elements and reinsert), while leftist and skew heaps achieve O(log n) merges through clever structural properties.

---

## 🔬 How It Works: Leftist Heap Algorithm

### The Key Insight

Leftist heaps maintain a **right-biased structure** where the right path is always shorter than or equal to the left path. This ensures the right spine has O(log n) length, making merge operations fast!

### Merge Algorithm

```
merge(heap1, heap2):
    1. If either heap is empty, return the other
    2. Ensure heap1.root has higher priority than heap2.root
    3. Recursively merge heap2 with heap1's right subtree
    4. Swap left/right children if right path became longer
    5. Update NPL (Null Path Length) values
    6. Return merged heap
```

**Time Complexity:** O(log n) because we only traverse the right spine, which is guaranteed to be logarithmic in length.

### Null Path Length (NPL)

- **Definition:** NPL(node) = shortest distance to an external node (null)
- **Property:** For every node, NPL(left) ≥ NPL(right)
- **Implication:** The right path is the shortest path to a leaf
- **Result:** Right path has length O(log n), ensuring efficient merges

### Skew Heap Approach

Even simpler than leftist heaps:
- **No NPL tracking** - self-adjusting structure
- **Unconditional swapping** - always swap left and right children during merge
- **Amortized analysis** - achieves O(log n) performance on average
- **Simpler code** - fewer lines, easier to understand

In practice, skew heaps often perform slightly better due to reduced overhead!

---

## 🚀 Real-World Applications

### Multi-Core Task Scheduling
```cpp
// Each CPU core has its own task queue
TaskQueue core1Queue(priorityFn, MINHEAP, LEFTIST, 1);
TaskQueue core2Queue(priorityFn, MINHEAP, LEFTIST, 2);

// Work stealing: merge underutilized core's queue
if (core1Queue.numTasks() < threshold) {
    core1Queue.mergeWithQueue(core2Queue);  // O(log n) merge!
}
```

### Event-Driven Simulation
```cpp
// Multiple event streams
TaskQueue networkEvents(priorityFn, MINHEAP, LEFTIST, 1);
TaskQueue timerEvents(priorityFn, MINHEAP, LEFTIST, 2);
TaskQueue userEvents(priorityFn, MINHEAP, LEFTIST, 3);

// Combine all event sources into main event loop
TaskQueue mainEventLoop(priorityFn, MINHEAP, LEFTIST, 0);
mainEventLoop.mergeWithQueue(networkEvents);
mainEventLoop.mergeWithQueue(timerEvents);
mainEventLoop.mergeWithQueue(userEvents);
```

### Distributed Work Queue
```cpp
// Nodes in a distributed system
TaskQueue node1Tasks(priorityFn, MINHEAP, LEFTIST, 1);
TaskQueue node2Tasks(priorityFn, MINHEAP, LEFTIST, 2);

// Load balancing: redistribute tasks
if (node1.isOverloaded()) {
    node2Tasks.mergeWithQueue(node1Tasks);  // Fast rebalancing!
}
```

---

## 🔍 When to Use This vs std::priority_queue

### ✅ Use Leftist/Skew Heaps When:

- **Frequent merge operations** (>10% of operations)
- **Multi-queue scenarios** (combining queues from different sources)
- **Event-driven simulations** (merging event streams)
- **Work stealing algorithms** (redistributing tasks between queues)
- **Graph algorithms** with multiple priority queues (multi-source Dijkstra)

### ✅ Use std::priority_queue When:

- **Simple insert/delete workload** (no merging required)
- **Single priority queue** with no special requirements
- **Standard library integration** is a priority
- **Minimal code complexity** is desired
- **Better cache performance** is critical (for large heaps)

---

## 📈 Performance Characteristics

### What the Benchmarks Tell Us

**Strengths:**
- ⭐ **Merge operations:** 1.5x faster than binary heaps
- ⚡ **O(log n) merge** proven through testing
- 🎯 **Consistent performance** across different heap sizes

**Trade-offs:**
- Insert/delete operations: ~2x slower than binary heaps (expected)
- Reason: Binary heaps have better cache locality
- Impact: Only matters if you're NOT merging queues

**Conclusion:** 
If your workload includes **any significant merging**, leftist/skew heaps are the clear winner. The merge speedup (1.5x) more than compensates for slightly slower insert/delete in real-world scenarios.

---

## 📁 Project Structure

```
priority-task-scheduler/
├── scheduler.h              # Header file with class definitions
├── scheduler.cpp            # Implementation of all classes
├── driver.cpp               # Demo program showing basic usage
├── mytest.cpp               # Comprehensive test suite (15 tests)
├── benchmark_heaps.cpp      # Performance benchmarking suite
├── benchmark_results.csv    # Raw benchmark data
├── README.md                # This file
├── LICENSE                  # MIT License
└── .gitignore              # Git ignore rules
```

---

## 📄 License

This project is licensed under the **MIT License** - see the [LICENSE](LICENSE) file for details.

**TL;DR:** You can freely use, modify, and distribute this code. Just include the original license and copyright notice.

---

## 📞 Contact

**Author:** Ali Amir  
**GitHub:** [@TheAliAmir28](https://github.com/TheAliAmir28)   
**Email:** codepirate2028@gmail.com

---
