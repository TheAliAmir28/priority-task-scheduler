#ifndef SCHEDULER_H
#define SCHEDULER_H
#include <stdexcept>
#include <iostream>
#include <string>
using namespace std;
class Grader;      // forward declaration (for grading purposes)
class Tester;      // forward declaration (for testing purposes)
class Scheduler;   // forward declaration 
class TaskQueue;   // forward declaration
class Task;        // forward declaration

// Constant parameters, min and max values
#define ROOTINDEX 1
#define DEFAULTTASKID 100000
const int MINTASKID = 100001;   // minimum task ID
const int MAXTASKID = 999999;   // maximum task ID
// The CPU load (temperature analog -> CPU usage)
const int MINLOAD = 30;         // lowest priority
const int MAXLOAD = 110;        // highest priority
// The memory usage percentage (moisture analog -> memory)
const int MINMEMORY = 1;        // highest priority (low memory usage)
const int MAXMEMORY = 100;      // lowest priority (high memory usage)
// Time of day - task scheduling windows
enum TIME {MORNING,NOON,AFTERNOON,NIGHT};
const int MINTIME = MORNING;    // highest priority
const int MAXTIME = NIGHT;      // lowest priority
// Task type based on resource requirements
enum TASKTYPE {LIGHT,MEDIUM,HEAVY,IO_BOUND,CPU_BOUND,NETWORK,DATABASE};
const int MINTYPE = LIGHT;      // lowest priority
const int MAXTYPE = DATABASE;   // highest priority

enum HEAPTYPE {MINHEAP, MAXHEAP, NOTYPE};
enum STRUCTURE {SKEW, LEFTIST, NOSTRUCT};

// Priority function pointer type
typedef int (*prifn_t)(const Task&);

class Task{
    public:
    friend class Grader;    // for grading purposes
    friend class Tester;    // for testing purposes
    friend class TaskQueue;
    Task(){
        m_taskID = DEFAULTTASKID; m_cpuLoad = MINLOAD;
        m_memoryUsage = MAXMEMORY; m_timeWindow = MAXTIME; m_taskType = MINTYPE;
        m_right = nullptr;
        m_left = nullptr;
        m_npl = 0;
    }
    Task(int ID, int cpuLoad, int memoryUsage, int timeWindow, int taskType){
        if (ID < MINTASKID || ID > MAXTASKID) m_taskID = DEFAULTTASKID;
        else m_taskID = ID;
        if (cpuLoad < MINLOAD || cpuLoad > MAXLOAD) m_cpuLoad = MINLOAD;
        else m_cpuLoad = cpuLoad;
        if (memoryUsage < MINMEMORY || memoryUsage > MAXMEMORY) m_memoryUsage = MAXMEMORY;
        else m_memoryUsage = memoryUsage;
        if (timeWindow < MINTIME || timeWindow > MAXTIME) m_timeWindow = MAXTIME;
        else m_timeWindow = timeWindow;
        if (taskType < MINTYPE || taskType > MAXTYPE) m_taskType = MINTYPE;
        else m_taskType = taskType;
        m_right = nullptr;
        m_left = nullptr;
        m_npl = 0;
    }
    int getTaskID() const {return m_taskID;}
    int getCPULoad() const {return m_cpuLoad;}
    int getMemoryUsage() const {return m_memoryUsage;}
    int getTimeWindow() const {return m_timeWindow;}
    string getTimeString() const {
        string result = "UNKNOWN";
        switch (m_timeWindow)
        {
        case MORNING: result = "MORNING"; break;
        case NOON: result = "NOON"; break;
        case AFTERNOON: result = "AFTERNOON"; break;
        case NIGHT: result = "NIGHT"; break;
        default: break;
        }
        return result;
    }
    int getTaskType() const {return m_taskType;}
    string getTypeString() const {
        string result = "UNKNOWN";
        switch (m_taskType)
        {
        case LIGHT: result = "LIGHT"; break;
        case MEDIUM: result = "MEDIUM"; break;
        case HEAVY: result = "HEAVY"; break;
        case IO_BOUND: result = "IO_BOUND"; break;
        case CPU_BOUND: result = "CPU_BOUND"; break;
        case NETWORK: result = "NETWORK"; break;
        case DATABASE: result = "DATABASE"; break;
        default: break;
        }
        return result;
    }
    
    // Overloaded insertion operators for Task
    friend ostream& operator<<(ostream& sout, const Task& task);

    private:
    int m_taskID;           // every task is identified by a unique ID
    // m_cpuLoad shows the CPU load at the calculation time
    // the lower the CPU load is the lower the priority is
    int m_cpuLoad;          // 30-110 (CPU usage percentage)
    // m_memoryUsage shows memory usage for the task at calculation time
    // a value of 1 indicates the highest priority (low memory usage)
    // a value of 100 indicates the lowest priority (high memory usage)
    int m_memoryUsage;      // 1-100 %
    // m_timeWindow shows the time window for task scheduling
    // the time of day is divided into 4 windows
    // a value of 0 means a higher priority
    // a value of 3 means a lower priority
    int m_timeWindow;       // 0-3, an enum type is defined for this
    // m_taskType shows the type of task based on resource requirements
    // a value of 0 means a lower priority, 
    // a value of 6 means a higher priority 
    int m_taskType;         // 0-6, an enum type is defined for this

    Task * m_right;         // right child
    Task * m_left;          // left child
    int m_npl;              // null path length for leftist heap
};

class TaskQueue{
    public:
    friend class Tester;    // for testing purposes
    friend class Scheduler;
    TaskQueue();
    TaskQueue(prifn_t priFn, HEAPTYPE heapType, STRUCTURE structure, int queuePriority);
    ~TaskQueue();
    TaskQueue(const TaskQueue& rhs);
    TaskQueue& operator=(const TaskQueue& rhs);
    bool insertTask(const Task& task);
    Task getNextTask();     // Return the highest priority task
    void mergeWithQueue(TaskQueue& rhs);
    void clear();
    int numTasks() const;   // Return number of nodes in queue
    void printTaskQueue() const; // Print the queue using preorder traversal
    prifn_t getPriorityFn() const;
    // Set a new priority function. Must rebuild the heap!!!
    void setPriorityFn(prifn_t priFn, HEAPTYPE heapType);
    HEAPTYPE getHeapType() const;
    STRUCTURE getStructure() const;
    // Set a new data structure (skew/leftist). Must rebuild the heap!!!
    void setStructure(STRUCTURE structure);
    void dump() const;      // For debugging purposes

    private:
    Task * m_heap;              // Pointer to root of the heap
    int m_size;                 // Current size of the heap
    prifn_t m_priorFunc;        // Function to compute priority
    HEAPTYPE m_heapType;        // either a MINHEAP or a MAXHEAP
    STRUCTURE m_structure;      // skew heap or leftist heap
    int m_queuePriority;        // this holds the priority of the queue

    void dump(Task *pos) const; // helper function for dump

    void clearHelper(Task* root);
    Task* mergeHelper(Task* h1, Task* h2);
    void swap(Task* &h1, Task* &h2);
    int getNPL(Task* t);
    void printTask(Task* t) const;
    Task* cloneHelper(Task* t);
    void rebuildHelper(Task* t);

};

class Scheduler{
    public:
    friend class Tester;    // for testing purposes
    Scheduler(int size);
    ~Scheduler();
    bool addQueue(TaskQueue & aQueue);      // enqueue function
    bool getQueue(TaskQueue & aQueue);      // dequeue function
    bool getTask(Task & aTask);
    bool getNthQueue(TaskQueue & aQueue, int n);
    void dump();            // For debugging purposes
    // change priority function for the Nth highest priority queue
    bool setPriorityFn(prifn_t priFn, HEAPTYPE heapType, int n);
    // change structure for the Nth highest priority queue
    bool setStructure(STRUCTURE structure, int n);

    private:
    TaskQueue * m_heap;     // Array to hold the heap
    int m_capacity;         // size of array
    int m_size;             // Current size of the heap

    void dump(int index);
};
#endif