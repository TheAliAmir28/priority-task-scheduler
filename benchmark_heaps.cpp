// Benchmarking Leftist/Skew Heaps vs std::priority_queue

#include "scheduler.h"
#include <iostream>
#include <queue>
#include <vector>
#include <chrono>
#include <random>
#include <fstream>
#include <iomanip>
#include <algorithm>

using namespace std;
using namespace chrono;

// Priority function for our heaps (min-heap based on memory usage)
int priorityFn(const Task &task) {
    return task.getMemoryUsage() + task.getTimeWindow();
}

// Random number generator
class Random {
public:
    Random(int min, int max) : m_min(min), m_max(max) {
        m_generator = mt19937(42); // Fixed seed for reproducibility
        m_dist = uniform_int_distribution<>(min, max);
    }
    int getRandNum() { return m_dist(m_generator); }
private:
    int m_min, m_max;
    mt19937 m_generator;
    uniform_int_distribution<> m_dist;
};

// Generate random tasks
vector<Task> generateTasks(int count) {
    vector<Task> tasks;
    Random idGen(MINTASKID, MAXTASKID);
    Random cpuGen(MINLOAD, MAXLOAD);
    Random memGen(MINMEMORY, MAXMEMORY);
    Random timeGen(MINTIME, MAXTIME);
    Random typeGen(MINTYPE, MAXTYPE);
    
    for (int i = 0; i < count; i++) {
        Task t(idGen.getRandNum(),
               cpuGen.getRandNum(),
               memGen.getRandNum(),
               timeGen.getRandNum(),
               typeGen.getRandNum());
        tasks.push_back(t);
    }
    return tasks;
}

//==============================================================================
// BENCHMARK 1: INSERT OPERATIONS
//==============================================================================

double benchmarkLeftistInsert(int numTasks) {
    TaskQueue queue(priorityFn, MINHEAP, LEFTIST, 1);
    vector<Task> tasks = generateTasks(numTasks);
    
    auto start = high_resolution_clock::now();
    for (const auto& task : tasks) {
        queue.insertTask(task);
    }
    auto end = high_resolution_clock::now();
    
    return duration_cast<microseconds>(end - start).count() / 1000.0; // milliseconds
}

double benchmarkSkewInsert(int numTasks) {
    TaskQueue queue(priorityFn, MINHEAP, SKEW, 1);
    vector<Task> tasks = generateTasks(numTasks);
    
    auto start = high_resolution_clock::now();
    for (const auto& task : tasks) {
        queue.insertTask(task);
    }
    auto end = high_resolution_clock::now();
    
    return duration_cast<microseconds>(end - start).count() / 1000.0;
}

// Comparator for std::priority_queue (min-heap)
struct TaskComparator {
    bool operator()(const Task& a, const Task& b) const {
        return priorityFn(a) > priorityFn(b); // Min-heap: greater priority at top
    }
};

double benchmarkStdPriorityQueueInsert(int numTasks) {
    priority_queue<Task, vector<Task>, TaskComparator> pq;
    vector<Task> tasks = generateTasks(numTasks);
    
    auto start = high_resolution_clock::now();
    for (const auto& task : tasks) {
        pq.push(task);
    }
    auto end = high_resolution_clock::now();
    
    return duration_cast<microseconds>(end - start).count() / 1000.0;
}

//==============================================================================
// BENCHMARK 2: DELETE-MIN OPERATIONS
//==============================================================================

double benchmarkLeftistDeleteMin(int numTasks) {
    TaskQueue queue(priorityFn, MINHEAP, LEFTIST, 1);
    vector<Task> tasks = generateTasks(numTasks);
    
    // First insert all tasks
    for (const auto& task : tasks) {
        queue.insertTask(task);
    }
    
    // Now benchmark delete operations
    auto start = high_resolution_clock::now();
    while (queue.numTasks() > 0) {
        queue.getNextTask();
    }
    auto end = high_resolution_clock::now();
    
    return duration_cast<microseconds>(end - start).count() / 1000.0;
}

double benchmarkSkewDeleteMin(int numTasks) {
    TaskQueue queue(priorityFn, MINHEAP, SKEW, 1);
    vector<Task> tasks = generateTasks(numTasks);
    
    for (const auto& task : tasks) {
        queue.insertTask(task);
    }
    
    auto start = high_resolution_clock::now();
    while (queue.numTasks() > 0) {
        queue.getNextTask();
    }
    auto end = high_resolution_clock::now();
    
    return duration_cast<microseconds>(end - start).count() / 1000.0;
}

double benchmarkStdPriorityQueueDeleteMin(int numTasks) {
    priority_queue<Task, vector<Task>, TaskComparator> pq;
    vector<Task> tasks = generateTasks(numTasks);
    
    for (const auto& task : tasks) {
        pq.push(task);
    }
    
    auto start = high_resolution_clock::now();
    while (!pq.empty()) {
        pq.pop();
    }
    auto end = high_resolution_clock::now();
    
    return duration_cast<microseconds>(end - start).count() / 1000.0;
}

//==============================================================================
// BENCHMARK 3: MERGE OPERATIONS (THE KEY ADVANTAGE!)
//==============================================================================

double benchmarkLeftistMerge(int numTasksPerQueue, int numMerges) {
    vector<Task> tasks = generateTasks(numTasksPerQueue * (numMerges + 1));
    
    // Create main queue
    TaskQueue mainQueue(priorityFn, MINHEAP, LEFTIST, 1);
    for (int i = 0; i < numTasksPerQueue; i++) {
        mainQueue.insertTask(tasks[i]);
    }
    
    auto start = high_resolution_clock::now();
    
    // Create and merge multiple queues
    int taskIndex = numTasksPerQueue;
    for (int m = 0; m < numMerges; m++) {
        TaskQueue tempQueue(priorityFn, MINHEAP, LEFTIST, 2);
        for (int i = 0; i < numTasksPerQueue; i++) {
            tempQueue.insertTask(tasks[taskIndex++]);
        }
        mainQueue.mergeWithQueue(tempQueue);
    }
    
    auto end = high_resolution_clock::now();
    
    return duration_cast<microseconds>(end - start).count() / 1000.0;
}

double benchmarkSkewMerge(int numTasksPerQueue, int numMerges) {
    vector<Task> tasks = generateTasks(numTasksPerQueue * (numMerges + 1));
    
    TaskQueue mainQueue(priorityFn, MINHEAP, SKEW, 1);
    for (int i = 0; i < numTasksPerQueue; i++) {
        mainQueue.insertTask(tasks[i]);
    }
    
    auto start = high_resolution_clock::now();
    
    int taskIndex = numTasksPerQueue;
    for (int m = 0; m < numMerges; m++) {
        TaskQueue tempQueue(priorityFn, MINHEAP, SKEW, 2);
        for (int i = 0; i < numTasksPerQueue; i++) {
            tempQueue.insertTask(tasks[taskIndex++]);
        }
        mainQueue.mergeWithQueue(tempQueue);
    }
    
    auto end = high_resolution_clock::now();
    
    return duration_cast<microseconds>(end - start).count() / 1000.0;
}

// For std::priority_queue, we simulate merge by extracting all elements and reinserting
double benchmarkStdPriorityQueueMerge(int numTasksPerQueue, int numMerges) {
    vector<Task> tasks = generateTasks(numTasksPerQueue * (numMerges + 1));
    
    priority_queue<Task, vector<Task>, TaskComparator> mainPQ;
    for (int i = 0; i < numTasksPerQueue; i++) {
        mainPQ.push(tasks[i]);
    }
    
    auto start = high_resolution_clock::now();
    
    int taskIndex = numTasksPerQueue;
    for (int m = 0; m < numMerges; m++) {
        priority_queue<Task, vector<Task>, TaskComparator> tempPQ;
        for (int i = 0; i < numTasksPerQueue; i++) {
            tempPQ.push(tasks[taskIndex++]);
        }
        
        // "Merge" by extracting all from temp and inserting into main
        // This is O(n) operation - the disadvantage of binary heaps!
        while (!tempPQ.empty()) {
            mainPQ.push(tempPQ.top());
            tempPQ.pop();
        }
    }
    
    auto end = high_resolution_clock::now();
    
    return duration_cast<microseconds>(end - start).count() / 1000.0;
}

//==============================================================================
// BENCHMARK 4: MIXED WORKLOAD
// 40% insert, 40% deleteMin, 20% merge
//==============================================================================

double benchmarkLeftistMixed(int numOperations) {
    TaskQueue mainQueue(priorityFn, MINHEAP, LEFTIST, 1);
    vector<Task> tasks = generateTasks(numOperations);
    int taskIndex = 0;
    
    auto start = high_resolution_clock::now();
    
    for (int i = 0; i < numOperations; i++) {
        int op = i % 10; // Pattern: 0-3 insert, 4-7 delete, 8-9 merge
        
        if (op < 4 && taskIndex < (int)tasks.size()) {
            // Insert operation (40%)
            mainQueue.insertTask(tasks[taskIndex++]);
        } else if (op < 8 && mainQueue.numTasks() > 0) {
            // DeleteMin operation (40%)
            mainQueue.getNextTask();
        } else if (taskIndex + 10 < (int)tasks.size()) {
            // Merge operation (20%)
            TaskQueue tempQueue(priorityFn, MINHEAP, LEFTIST, 2);
            for (int j = 0; j < 10; j++) {
                tempQueue.insertTask(tasks[taskIndex++]);
            }
            mainQueue.mergeWithQueue(tempQueue);
        }
    }
    
    auto end = high_resolution_clock::now();
    
    return duration_cast<microseconds>(end - start).count() / 1000.0;
}

double benchmarkStdPriorityQueueMixed(int numOperations) {
    priority_queue<Task, vector<Task>, TaskComparator> mainPQ;
    vector<Task> tasks = generateTasks(numOperations);
    int taskIndex = 0;
    
    auto start = high_resolution_clock::now();
    
    for (int i = 0; i < numOperations; i++) {
        int op = i % 10;
        
        if (op < 4 && taskIndex < (int)tasks.size()) {
            mainPQ.push(tasks[taskIndex++]);
        } else if (op < 8 && !mainPQ.empty()) {
            mainPQ.pop();
        } else if (taskIndex + 10 < (int)tasks.size()) {
            priority_queue<Task, vector<Task>, TaskComparator> tempPQ;
            for (int j = 0; j < 10; j++) {
                tempPQ.push(tasks[taskIndex++]);
            }
            while (!tempPQ.empty()) {
                mainPQ.push(tempPQ.top());
                tempPQ.pop();
            }
        }
    }
    
    auto end = high_resolution_clock::now();
    
    return duration_cast<microseconds>(end - start).count() / 1000.0;
}

//==============================================================================
// MAIN BENCHMARK RUNNER
//==============================================================================

void runBenchmark(const string& testName, int size, 
                  double leftistTime, double skewTime, double stdTime) {
    cout << "\n" << testName << " (Size: " << size << ")" << endl;
    cout << "  Leftist Heap:        " << fixed << setprecision(2) << leftistTime << " ms" << endl;
    cout << "  Skew Heap:           " << fixed << setprecision(2) << skewTime << " ms" << endl;
    cout << "  std::priority_queue: " << fixed << setprecision(2) << stdTime << " ms" << endl;
    
    double leftistSpeedup = stdTime / leftistTime;
    double skewSpeedup = stdTime / skewTime;
    
    cout << "  Leftist Speedup:     " << fixed << setprecision(2) << leftistSpeedup << "x" << endl;
    cout << "  Skew Speedup:        " << fixed << setprecision(2) << skewSpeedup << "x" << endl;
}

int main() {
    cout << "==============================================================" << endl;
    cout << "   HEAP PERFORMANCE BENCHMARKS" << endl;
    cout << "   Comparing Leftist/Skew Heaps vs std::priority_queue" << endl;
    cout << "==============================================================" << endl;
    
    // Open CSV file for results
    ofstream csvFile("benchmark_results.csv");
    csvFile << "Test,Size,Leftist_ms,Skew_ms,StdPQ_ms,Leftist_Speedup,Skew_Speedup\n";
    
    vector<int> sizes = {100, 1000, 10000};
    
    //==========================================================================
    // TEST 1: INSERT OPERATIONS
    //==========================================================================
    cout << "\n\n========== TEST 1: INSERT OPERATIONS ==========" << endl;
    for (int size : sizes) {
        double leftist = benchmarkLeftistInsert(size);
        double skew = benchmarkSkewInsert(size);
        double stdpq = benchmarkStdPriorityQueueInsert(size);
        
        runBenchmark("Insert Test", size, leftist, skew, stdpq);
        
        csvFile << "Insert," << size << "," 
                << leftist << "," << skew << "," << stdpq << ","
                << (stdpq/leftist) << "," << (stdpq/skew) << "\n";
    }
    
    //==========================================================================
    // TEST 2: DELETE-MIN OPERATIONS
    //==========================================================================
    cout << "\n\n========== TEST 2: DELETE-MIN OPERATIONS ==========" << endl;
    for (int size : sizes) {
        double leftist = benchmarkLeftistDeleteMin(size);
        double skew = benchmarkSkewDeleteMin(size);
        double stdpq = benchmarkStdPriorityQueueDeleteMin(size);
        
        runBenchmark("DeleteMin Test", size, leftist, skew, stdpq);
        
        csvFile << "DeleteMin," << size << "," 
                << leftist << "," << skew << "," << stdpq << ","
                << (stdpq/leftist) << "," << (stdpq/skew) << "\n";
    }
    
    //==========================================================================
    // TEST 3: MERGE OPERATIONS (THE BIG ONE!)
    //==========================================================================
    cout << "\n\n========== TEST 3: MERGE OPERATIONS (KEY TEST!) ==========" << endl;
    vector<int> mergeSizes = {100, 1000, 5000};
    int numMerges = 10; // Merge 10 queues into main queue
    
    for (int size : mergeSizes) {
        double leftist = benchmarkLeftistMerge(size, numMerges);
        double skew = benchmarkSkewMerge(size, numMerges);
        double stdpq = benchmarkStdPriorityQueueMerge(size, numMerges);
        
        runBenchmark("Merge Test (10 merges)", size, leftist, skew, stdpq);
        
        csvFile << "Merge," << size << "," 
                << leftist << "," << skew << "," << stdpq << ","
                << (stdpq/leftist) << "," << (stdpq/skew) << "\n";
    }
    
    //==========================================================================
    // TEST 4: MIXED WORKLOAD
    //==========================================================================
    cout << "\n\n========== TEST 4: MIXED WORKLOAD ==========" << endl;
    cout << "(40% insert, 40% deleteMin, 20% merge)" << endl;
    
    for (int size : sizes) {
        double leftist = benchmarkLeftistMixed(size);
        double stdpq = benchmarkStdPriorityQueueMixed(size);
        
        cout << "\nMixed Workload (Size: " << size << ")" << endl;
        cout << "  Leftist Heap:        " << fixed << setprecision(2) << leftist << " ms" << endl;
        cout << "  std::priority_queue: " << fixed << setprecision(2) << stdpq << " ms" << endl;
        cout << "  Leftist Speedup:     " << fixed << setprecision(2) << (stdpq/leftist) << "x" << endl;
        
        csvFile << "Mixed," << size << "," 
                << leftist << ",N/A," << stdpq << ","
                << (stdpq/leftist) << ",N/A\n";
    }
    
    csvFile.close();
    
    cout << "\n==============================================================" << endl;
    cout << "  Benchmark Complete!" << endl;
    cout << "  Results saved to: benchmark_results.csv" << endl;
    cout << "==============================================================" << endl;
    
    return 0;
}