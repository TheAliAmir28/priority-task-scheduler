#include "scheduler.h"
// Default Constructor: Initialize members to default
TaskQueue::TaskQueue() : m_heap(nullptr), m_size(0), m_priorFunc(nullptr), m_heapType(NOTYPE), m_structure(NOSTRUCT), m_queuePriority(0) {}
// Overloaded Constructor: Initialize members to parameter values
TaskQueue::TaskQueue(prifn_t priFn, HEAPTYPE heapType, STRUCTURE structure, int queuePriority) : m_heap(nullptr), m_size(0), m_priorFunc(priFn), m_heapType(heapType), m_structure(structure), m_queuePriority(queuePriority) {}
// Destructor: Does cleanup
TaskQueue::~TaskQueue() {
    // Call clear for cleanup
    clear();
    // Set all members to default
    m_heap = nullptr;
    m_size = 0;
    m_priorFunc = nullptr;
    m_heapType = NOTYPE;
    m_structure = NOSTRUCT;
    m_queuePriority = 0;
}
// Helper Function: Deletes nodes
void TaskQueue::clearHelper(Task* root) {
    // If root is nullptr, return immediately, nothing to delete.
    if (root == nullptr) {
        return;
    }
    // Go left
    clearHelper(root->m_left);
    // Go right
    clearHelper(root->m_right);
    // Delete
    delete root;
    root = nullptr;
}
// Clear: Calls helper clear function
void TaskQueue::clear() {
    // Call helper to execute cleanup
    clearHelper(m_heap);
    // Set members to default
    m_heap = nullptr;
    m_size = 0;
    m_queuePriority = 0;
}
// cloneHelper: Clones nodes from rhs for assignment operator and copy constructor
Task* TaskQueue::cloneHelper(Task* t) {
    // Base case
    if (t == nullptr) {
        return nullptr;
    }
    // Create the new task
    Task* newTask = new Task();
    // Assign member values
    newTask->m_taskID = t->m_taskID;
    newTask->m_cpuLoad = t->m_cpuLoad;
    newTask->m_memoryUsage = t->m_memoryUsage;
    newTask->m_timeWindow = t->m_timeWindow;
    newTask->m_taskType = t->m_taskType;
    newTask->m_npl = t->m_npl;
    newTask->m_left = nullptr;
    newTask->m_right = nullptr;
    // Create left nodes
    newTask->m_left = cloneHelper(t->m_left);
    // Create right nodes
    newTask->m_right = cloneHelper(t->m_right);

    return newTask;
}
// Copy constructor: Makes a deep copy of the rhs object
TaskQueue::TaskQueue(const TaskQueue& rhs) {
    // Set member values
    this->m_priorFunc = rhs.m_priorFunc;
    this->m_structure = rhs.m_structure;
    this->m_heapType = rhs.m_heapType;
    this->m_size = rhs.m_size;
    this->m_queuePriority = rhs.m_queuePriority;
    // Clone rhs structure
    this->m_heap = cloneHelper(rhs.m_heap);
}
// Assignment operator: Creates an exact same copy of rhs
TaskQueue& TaskQueue::operator=(const TaskQueue& rhs) {
    // Prevent self-assignment
    if (this == &rhs) {
        return *this;
    }
    // Clear any data remaining before copying
    clear();
    // Set member values
    m_priorFunc = rhs.m_priorFunc;
    m_structure = rhs.m_structure;
    m_heapType = rhs.m_heapType;
    m_size = rhs.m_size;
    m_queuePriority = rhs.m_queuePriority;
    // Clone rhs structure
    m_heap = cloneHelper(rhs.m_heap);

    return *this;

}
// getNPL: returns the npl of the passed-in task
int TaskQueue::getNPL(Task* t) {
    return t != nullptr ? t->m_npl : -1;
}
// swap: Performs swap on the two nodes
void TaskQueue::swap(Task* &h1, Task* &h2) {
    // Perform swap
    Task* temp = h1;
    h1 = h2;
    h2 = temp;
}
// mergeHelper: Merges the two subtrees
Task* TaskQueue::mergeHelper(Task* h1, Task* h2) {
    // If one heap is empty, the other one becomes the result
    if (h1 == nullptr) {
        return h2;
    }
    if (h2 == nullptr) {
        return h1;
    }
    // Get priority for each task
    int priorityh1 = m_priorFunc(*h1);
    int priorityh2 = m_priorFunc(*h2);
    // Perform swap depending on the heap type and priorities to get new root
    if (m_heapType == MINHEAP) {
        if (priorityh1 > priorityh2) {
            swap(h1, h2);
        }
    } else if (m_heapType == MAXHEAP) {
        if (priorityh1 < priorityh2) {
            swap(h1, h2);
        }
    }
    // Merge h2 with h1's right child
    h1->m_right = mergeHelper(h1->m_right, h2);
    // If structure is Skew, simply swap left and right children
    if (m_structure == SKEW) {
        swap(h1->m_left, h1->m_right);
    // If structure is Leftist
    } else if (m_structure == LEFTIST) {
        // Calculate NPL for both children
        int leftTaskNPL = getNPL(h1->m_left);
        int rightTaskNPL = getNPL(h1->m_right);
        // If right is heavier than left, perform swap
        if (rightTaskNPL > leftTaskNPL) {
            swap(h1->m_left, h1->m_right);
        }
        // Update NPL
        h1->m_npl = 1 + (leftTaskNPL < rightTaskNPL ? leftTaskNPL : rightTaskNPL);
    }
    return h1;

}
// mergeWithQueue: Merges 'this' queue with rhs
void TaskQueue::mergeWithQueue(TaskQueue& rhs) {
    // Check self-merge
    if (&rhs == this) {
        throw domain_error("Doing self-merge");
    }
    // Both need to have the same structure and priority function
    if (m_structure != rhs.m_structure) {
        throw domain_error("Different structure");
    } 
    if (m_priorFunc != rhs.m_priorFunc) {
        throw domain_error("Different priority function");
    }
    // Merge both sides
    m_heap = mergeHelper(m_heap, rhs.m_heap);
    // Update size
    m_size += rhs.m_size;
    // Reset rhs
    rhs.m_heap = nullptr;
    rhs.m_size = 0;

}
// insertTask: Inserts a new task into the queue
bool TaskQueue::insertTask(const Task& task) {
    // Can't insert without a way to determine priority
    if (m_priorFunc == nullptr) {
        return false;
    }
    // if task object doesn't provide valid priority value, then cannot insert
    if (m_priorFunc(task) == 0) {
        return false;
    }
    // Create the new task
    Task* newTask = new Task(task);
    // Insert the new task
    m_heap = mergeHelper(m_heap, newTask);
    // Increment size
    m_size++;
    
    return true;  
}
// numTasks: Returns size of queue
int TaskQueue::numTasks() const {
    // return size
    return m_size;
}
// getPriorityFn: Return priority function
prifn_t TaskQueue::getPriorityFn() const {
    return m_priorFunc;
}
// getHeapType: Returns the heap type
HEAPTYPE TaskQueue::getHeapType() const {
    return m_heapType;
}
// getNextTask: Extract and return highest priority task
Task TaskQueue::getNextTask() {
    // Check for empty queue
    if (m_heap == nullptr) {
        throw out_of_range("Empty queue");
    }
    // Save root
    Task root = *m_heap;
    // Get left and right sub trees
    Task* leftSide = m_heap->m_left;
    Task* rightSide = m_heap->m_right;
    // Delete root task
    delete m_heap;
    // Merge left and right trees
    m_heap = mergeHelper(leftSide, rightSide);
    // Decrement size
    m_size--;
    return root;
}
// rebuildHelper: rebuild the heap without new allocations
void TaskQueue::rebuildHelper(Task* t) {
    if (t == nullptr) {
        return;
    }
    // Get the task's left and right children
    Task* leftTask = t->m_left;
    Task* rightTask = t->m_right;
    // Disconnect its children
    t->m_left = nullptr;
    t->m_right = nullptr;
    t->m_npl = 0;
    // Merge the heap
    m_heap = mergeHelper(m_heap, t);
    m_size++;
    // Rebuild downward
    rebuildHelper(leftTask);
    rebuildHelper(rightTask);
}
// setPriorityFn: Sets a new priority function and its corresponding heap type 
void TaskQueue::setPriorityFn(prifn_t priFn, HEAPTYPE heapType) {
    // Save old queue's root
    Task* queueRoot = m_heap;
    // Reset members
    m_heap = nullptr;
    m_size = 0;
    // Set new priority function and heap type
    m_priorFunc = priFn;
    m_heapType = heapType;
    // Rebuild heap
    rebuildHelper(queueRoot);
}
// setStructure: Sets the data structure and rebuilds
void TaskQueue::setStructure(STRUCTURE structure){
    // Save old queue's root
    Task* queueRoot = m_heap;
    // Reset members
    m_heap = nullptr;
    m_size = 0;
    // Set new structure
    m_structure = structure;
    // Rebuild Heap  
    rebuildHelper(queueRoot);
}
// getStructure: Returns structure type
STRUCTURE TaskQueue::getStructure() const {
    return m_structure;
}
// printTask: Prints tasks in pre-order traversal
void TaskQueue::printTask(Task* t) const {
    if (t == nullptr) {
        return;
    }
    // Print task using overloaded << operator
    cout << *t << endl;
    printTask(t->m_left);
    printTask(t->m_right);
}
// printTaskQueue: Prints queue
void TaskQueue::printTaskQueue() const {
    // Empty queue check
    if (m_heap == nullptr) {
        return;
    }
    // Print contents
    cout << "Contents of the queue: " << endl;
    printTask(m_heap);
}

void TaskQueue::dump() const {
  if (m_size == 0) {
    cout << "Empty heap.\n" ;
  } else {
    cout << "Queue " << m_queuePriority << ": => ";
    dump(m_heap);
  }
  cout << endl;
}
void TaskQueue::dump(Task *pos) const {
  if ( pos != nullptr ) {
    cout << "(";
    dump(pos->m_left);
    if (m_structure == SKEW)
        cout << m_priorFunc(*pos) << ":" << pos->m_taskID;
    else
        cout << m_priorFunc(*pos) << ":" << pos->m_taskID << ":" << pos->m_npl;
    dump(pos->m_right);
    cout << ")";
  }
}

ostream& operator<<(ostream& sout, const Task& task) {
  sout << "Task ID: " << task.getTaskID() 
        << ", CPU load: " << task.getCPULoad()
        << ", memory usage: " << task.getMemoryUsage() << "%"
        << ", time window: " << task.getTimeString()
        << ", task type: " << task.getTypeString();
  return sout;
}

//////////////////////////////////////////////////////////////
// Constructor
Scheduler::Scheduler(int size){
    // Allocate array
    m_heap = new TaskQueue[size + 1];
    m_size = 0;
    m_capacity = size;
  
}
// Destructor
Scheduler::~Scheduler(){
    // Deallocate heap
    delete [] m_heap;
    m_heap = nullptr;
    m_size = 0;
    m_capacity = 0;
  
}
// addQueue: Insert new queue into the heap
bool Scheduler::addQueue(TaskQueue & aQueue){
    // If heap is full, then cannot insert
    if (m_size == m_capacity) {
        return false;
    }
    // Increase heap size and insert queue
    m_size++;
    m_heap[m_size] = aQueue;

    // Maintain min-heap property
    int childNode = m_size;
    int parentNode = m_size/2;
    // Loop until we reach root or we find correct location
    while (parentNode >= 1 && m_heap[childNode].m_queuePriority < m_heap[parentNode].m_queuePriority) {
        // Swap if child priority is less than parent priority
        swap(m_heap[childNode], m_heap[parentNode]);
        // Update nodes
        childNode = parentNode;
        parentNode = childNode/2;
    }
    // Return true to indicate success
    return true;
}
// Dequeues the Queue with highest priority
bool Scheduler::getQueue(TaskQueue & aQueue){
    // If nothing is in heap, then can't get
    if (m_size == 0) {
        return false;
    }
    // Return the queue
    aQueue = m_heap[ROOTINDEX];
    // Bring last element to the root and decrement size
    m_heap[ROOTINDEX] = m_heap[m_size];
    m_size--;

    // Maintain min-heap property
    int queue = ROOTINDEX;

    // Set flag for loop
    bool compare = true;
    
    while (compare) {
        // Left child
        int leftQueue = queue * 2;
        // Right child
        int rightQueue = 0;
        // Smallest of the left and right children
        int minChildQueue = 0;
        // No need to maintain min-heap property if children don't exist
        if (leftQueue > m_size) {
            return true;
        }
        // If right child exists, set it and compute smaller child
        if ((queue * 2) + 1 <= m_size) {
            rightQueue = (queue * 2) + 1;
            minChildQueue = m_heap[leftQueue].m_queuePriority < m_heap[rightQueue].m_queuePriority ? leftQueue : rightQueue;
        // If right child doesn't exist, then only use left child
        } else {
            minChildQueue = leftQueue;
        }
        // If child priority is greater than parent priority, then swap and update
        if (m_heap[minChildQueue].m_queuePriority < m_heap[queue].m_queuePriority) {
            swap(m_heap[queue], m_heap[minChildQueue]);
            queue = minChildQueue;
        // Otherwise, queue is in the correct location and we can exit
        } else {
            compare = false;
        }
    }
    return true;
}
// getNthQueue: Dequeues the Nth highest priority Queue object
bool Scheduler::getNthQueue(TaskQueue & aQueue, int n){
    // Empty heap
    if (m_size == 0) {
        return false;
    }  
    // Invalid n term
    if (n <= 0 || n > m_size) {
        return false;
    }
    // Create temporary array to hold removed queues
    TaskQueue* temp = new TaskQueue[m_size];
    TaskQueue heldQueue;
    int j = 0;
    // Remove root n-1 times
    for (int i = 0; i < n-1; i++) {
        if (getQueue(heldQueue) == false) {
            delete [] temp;
            return false;
        }
        // Store the removed queue in the temporary array
        temp[j] = heldQueue;
        j++;
    }
    // Remove one last time to eliminate nth queue
    getQueue(aQueue);
    // Reinsert the queues in the temporary array
    for (int i = 0; i < j; i++) {
        addQueue(temp[i]);
    }
    // Delete array
    delete [] temp;
    return true;
}
void Scheduler::dump(){
    dump(ROOTINDEX);
    cout << endl;
}
void Scheduler::dump(int index){
  if (index <= m_size){
    cout << "(";
    dump(index*2);
    cout << m_heap[index].m_queuePriority;
    dump(index*2 + 1);
    cout << ")";
  }
}
// setPriorityFn: Converts the type of heap in the Nth highest priority Queue. 
bool Scheduler::setPriorityFn(prifn_t priFn, HEAPTYPE heapType, int n){
    // Empty heap
    if (m_size == 0) {
        return false;
    }  
    // Invalid n term
    if (n <= 0 || n > m_size) {
        return false;
    }
    // Get the nth queue
    TaskQueue nthQueue;
    if (getNthQueue(nthQueue, n) == false) {
        return false;
    }
    // Change heap type
    nthQueue.setPriorityFn(priFn, heapType);
    // Insert queue back into the heap
    addQueue(nthQueue);
    
    return true;
}
// Converts the structure of the heap in the Nth highest priority Queue
bool Scheduler::setStructure(STRUCTURE structure, int n){
    // Empty heap
    if (m_size == 0) {
        return false;
    }  
    // Invalid n term
    if (n <= 0 || n > m_size) {
        return false;
    }
    // Get the nth queue
    TaskQueue nthQueue;
    if (getNthQueue(nthQueue, n) == false) {
        return false;
    }
    // Change structure
    nthQueue.setStructure(structure);
    // Insert back the nth queue
    addQueue(nthQueue);

    return true;
  
}
// getTask: Dequeues the highest priority Task from the highest priority Queue and returns it in the parameter aTask
bool Scheduler::getTask(Task & aTask) {
    // Empty heap
    if (m_size == 0) {
        return false;
    }

    TaskQueue topQueue;

    // Loop until we find a queue with tasks
    while (m_size > 0) {
        bool gotQueue = getQueue(topQueue);
        // If reach the end and no queue has tasks, return false
        if (!gotQueue) {
            return false;
        }

        // If queue has tasks, then extract its highest-priority task
        if (topQueue.numTasks() > 0) {
            aTask = topQueue.getNextTask();
            // If after removal, there still remain tasks in the queue, then insert back the queue
            if (topQueue.numTasks() > 0) {
                addQueue(topQueue);
            }

            return true;
        }
    }
    return false;
}