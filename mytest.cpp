#include "scheduler.h"
#include <iostream>
#include <math.h>
#include <algorithm>
#include <random>
#include <vector>

using namespace std;

enum RANDOM {UNIFORMINT, UNIFORMREAL, NORMAL, SHUFFLE};
class Random {
public:
    Random(){}
    Random(int min, int max, RANDOM type=UNIFORMINT, int mean=50, int stdev=20) : m_min(min), m_max(max), m_type(type)
    {
        if (type == NORMAL){
            //the case of NORMAL to generate integer numbers with normal distribution
            m_generator = mt19937(m_device());
            //the data set will have the mean of 50 (default) and standard deviation of 20 (default)
            //the mean and standard deviation can change by passing new values to constructor 
            m_normdist = normal_distribution<>(mean,stdev);
        }
        else if (type == UNIFORMINT) {
            //the case of UNIFORMINT to generate integer numbers
            // Using a fixed seed value generates always the same sequence
            // of pseudorandom numbers, e.g. reproducing scientific experiments
            // here it helps us with testing since the same sequence repeats
            m_generator = mt19937(10);// 10 is the fixed seed value
            m_unidist = uniform_int_distribution<>(min,max);
        }
        else if (type == UNIFORMREAL) { //the case of UNIFORMREAL to generate real numbers
            m_generator = mt19937(10);// 10 is the fixed seed value
            m_uniReal = uniform_real_distribution<double>((double)min,(double)max);
        }
        else { //the case of SHUFFLE to generate every number only once
            m_generator = mt19937(m_device());
        }
    }
    void setSeed(int seedNum){
        // we have set a default value for seed in constructor
        // we can change the seed by calling this function after constructor call
        // this gives us more randomness
        m_generator = mt19937(seedNum);
    }
    void init(int min, int max){
        m_min = min;
        m_max = max;
        m_type = UNIFORMINT;
        m_generator = mt19937(10);// 10 is the fixed seed value
        m_unidist = uniform_int_distribution<>(min,max);
    }
    void getShuffle(vector<int> & array){
        // this function provides a list of all values between min and max
        // in a random order, this function guarantees the uniqueness
        // of every value in the list
        // the user program creates the vector param and passes here
        // here we populate the vector using m_min and m_max
        for (int i = m_min; i<=m_max; i++){
            array.push_back(i);
        }
        shuffle(array.begin(),array.end(),m_generator);
    }

    void getShuffle(int array[]){
        // this function provides a list of all values between min and max
        // in a random order, this function guarantees the uniqueness
        // of every value in the list
        // the param array must be of the size (m_max-m_min+1)
        // the user program creates the array and pass it here
        vector<int> temp;
        for (int i = m_min; i<=m_max; i++){
            temp.push_back(i);
        }
        shuffle(temp.begin(), temp.end(), m_generator);
        vector<int>::iterator it;
        int i = 0;
        for (it=temp.begin(); it != temp.end(); it++){
            array[i] = *it;
            i++;
        }
    }

    int getRandNum(){
        // this function returns integer numbers
        // the object must have been initialized to generate integers
        int result = 0;
        if(m_type == NORMAL){
            //returns a random number in a set with normal distribution
            //we limit random numbers by the min and max values
            result = m_min - 1;
            while(result < m_min || result > m_max)
                result = m_normdist(m_generator);
        }
        else if (m_type == UNIFORMINT){
            //this will generate a random number between min and max values
            result = m_unidist(m_generator);
        }
        return result;
    }

    double getRealRandNum(){
        // this function returns real numbers
        // the object must have been initialized to generate real numbers
        double result = m_uniReal(m_generator);
        // a trick to return numbers only with two deciaml points
        // for example if result is 15.0378, function returns 15.03
        // to round up we can use ceil function instead of floor
        result = floor(result*100.0)/100.0;
        return result;
    }

    string getRandString(int size){
        // the parameter size specifies the length of string we ask for
        // to use ASCII char the number range in constructor must be set to 97 - 122
        // and the Random type must be UNIFORMINT (it is default in constructor)
        string output = "";
        for (int i=0;i<size;i++){
            output = output + (char)getRandNum();
        }
        return output;
    }
    
    int getMin(){return m_min;}
    int getMax(){return m_max;}
    private:
    int m_min;
    int m_max;
    RANDOM m_type;
    random_device m_device;
    mt19937 m_generator;
    normal_distribution<> m_normdist;//normal distribution
    uniform_int_distribution<> m_unidist;//integer uniform distribution
    uniform_real_distribution<double> m_uniReal;//real uniform distribution

};

// the followings are sample priority functions to be used by TaskQueue class
// Priority functions compute an integer priority for a task.
int priorityFn1(const Task &task);// works with a MAXHEAP
int priorityFn2(const Task &task);// works with a MINHEAP

int priorityFn1(const Task &task) {
    //needs MAXHEAP
    //priority value is determined based on some criteria
    //priority value falls in the range [30-116]
    //the highest priority would be 110+6 = 116
    //the lowest priority would be 30+0 = 30
    //the larger value means the higher priority
    int minValue = 30;
    int maxValue = 116;
    int priority = task.getCPULoad() + task.getTaskType();
    if (priority >= minValue && priority <= maxValue)
        return priority;
    else
        return 0; // this is an invalid order object
}

int priorityFn2(const Task &task) {
    //needs MINHEAP
    //priority value is determined based on some criteria
    //priority value falls in the range [1-103]
    //the highest priority would be 1+0 = 1
    //the lowest priority would be 100+3 = 103
    //the smaller value means the higher priority
    int minValue = 1;
    int maxValue = 103;
    int priority = task.getMemoryUsage() + task.getTimeWindow();
    if (priority >= minValue && priority <= maxValue)
        return priority;
    else
        return 0; // this is an invalid order object
}

class Tester{
    public:
    // populateTaskQueue: Helper. Populate the queue
    void populateTaskQueue(TaskQueue &queue) {
        // Create random objects for each category
        Random randomID(MINTASKID, MAXTASKID);
        Random randomCPULoad(MINLOAD, MAXLOAD);
        Random randomMemory(MINMEMORY, MAXMEMORY);
        Random randomTimeWindow(MINTIME, MAXTIME);
        Random randomTaskType(MINTYPE, MAXTYPE);
        
        // Insert 300 tasks into queue
        for (int i = 0; i < 300; i++) {
            int id = randomID.getRandNum();
            int cpuLoad = randomCPULoad.getRandNum();
            int memUsage = randomMemory.getRandNum();
            int timeWin = randomTimeWindow.getRandNum();
            int taskType = randomTaskType.getRandNum();

            Task t(id, cpuLoad, memUsage, timeWin, taskType);
            queue.insertTask(t);
        }
    }
    // checkHeapPriority: Helper function. Checks if heap property is maintained
    bool checkHeapProperty(Task* c, prifn_t priFn, HEAPTYPE hType) {
        // Base case
        if (c == nullptr) {
            return true;
        }
        // Get task's priority
        int taskPriority = priFn(*c);
        int leftTaskPriority = 0, rightTaskPriority = 0;
        // Compute left task's priority if it exists
        if (c->m_left != nullptr) {
            leftTaskPriority = priFn(*(c->m_left));
            // Check if heap property is maintained depending on the heap type
            if (hType == MINHEAP && taskPriority > leftTaskPriority) {
                return false;
            }

            if (hType == MAXHEAP && taskPriority < leftTaskPriority) {
                return false;
            }
        }
        // Compute right task's priority if it exists
        if (c->m_right != nullptr) {
            rightTaskPriority = priFn(*(c->m_right));
            // Check is heap property is maintained depending on the heap type
            if (hType == MINHEAP && taskPriority > rightTaskPriority) {
                return false;
            }

            if (hType == MAXHEAP && taskPriority < rightTaskPriority) {
                return false;
            }
        }
        // Recursively go through the heap
        return checkHeapProperty(c->m_left, priFn, hType) && checkHeapProperty(c->m_right, priFn, hType);
    }
    // testInsertNormalMinHeap: Test insertion for a normal case of min-heap
    bool testInsertNormalMinHeap() {
        // Create queue with min heap type
        TaskQueue testQueue(priorityFn2, MINHEAP, SKEW, 10);
        // Populate queue
        populateTaskQueue(testQueue);
        // Check if heap property is maintained
        return checkHeapProperty(testQueue.m_heap, testQueue.getPriorityFn(), testQueue.getHeapType());
    }
    // testInsertNormalMaxHeap: Test insertion for a normal case of max-heap
    bool testInsertNormalMaxHeap() {
        // Create queue with min heap type
        TaskQueue testQueue(priorityFn1, MAXHEAP, SKEW, 10);
        // Populate queue
        populateTaskQueue(testQueue);
        // Check if heap property is maintained
        return checkHeapProperty(testQueue.m_heap, testQueue.getPriorityFn(), testQueue.getHeapType());
    }
    // testRemoveNormalMinHeap: Test removal for a normal case of min-heap
    bool testRemoveNormalMinHeap() {
        // Create queue with min heap type
        TaskQueue testQueue(priorityFn2, MINHEAP, SKEW, 10);
        // Populate queue
        populateTaskQueue(testQueue);
        // Remove initial root and get its priority
        int prevRootPriority = priorityFn2(testQueue.getNextTask());
        // Loop until we've considered all crops
        while (testQueue.numTasks() > 0) {
            // Remove new root and get its priority
            int currRootPriority = priorityFn2(testQueue.getNextTask());
            // The new root's priority should be greater than the previous root's priority.
            if (prevRootPriority > currRootPriority) {
                return false;
            }
            // Update for next comparison
            prevRootPriority = currRootPriority;
        }
        return true;
    }

    // testRemoveNormalMaxHeap: Test removal for a normal case of max-heap
    bool testRemoveNormalMaxHeap() {
        // Create queue with max heap type
        TaskQueue testQueue(priorityFn1, MAXHEAP, SKEW, 10);
        // Populate queue
        populateTaskQueue(testQueue);
        // Remove initial root and get its priority
        int prevRootPriority = priorityFn1(testQueue.getNextTask());
        // Loop until we've considered all crops
        while (testQueue.numTasks() > 0) {
            // Remove new root and get its priority
            int currRootPriority = priorityFn1(testQueue.getNextTask());
            // The new root's priority should be less than the previous root's priority.
            if (prevRootPriority < currRootPriority) {
                return false;
            }
            // Update for next comparison
            prevRootPriority = currRootPriority;
        }
        return true;
    }
    // checkNPL: Helper. Checks NPL value for every node
    bool checkNPL(Task* c) {
        // Base case
        if (c == nullptr) {
            return true;
        }
        // Compute left crop npl and right crop npl if the nodes exist
        int leftTaskNPL = -1, rightTaskNPL = -1;
        if (c->m_left != nullptr) {
            leftTaskNPL = c->m_left->m_npl;
        }
        if (c->m_right != nullptr) {
            rightTaskNPL = c->m_right->m_npl;
        }
        // This is the true npl value of the crop
        int cropNPL = 1 + (leftTaskNPL < rightTaskNPL ? leftTaskNPL : rightTaskNPL);
        // Compare the true npl value of the crop with the stored npl value
        if (c->m_npl != cropNPL) {
            return false;
        }
        // Leftist heap is heavier on left side so NPL of left subtree should be greater
        if (leftTaskNPL < rightTaskNPL) {
            return false;
        }
        // Check all nodes
        return checkNPL(c->m_left) && checkNPL(c->m_right);

    }
    // testLeftistNPL: Test all nodes in a leftist heap have the correct NPL value.
    bool testLeftistNPL() {
        // Create queue with min heap type
        TaskQueue testQueue(priorityFn2, MINHEAP, LEFTIST, 10);
        // Populate TaskQueue
        populateTaskQueue(testQueue);
        // Run NPL check
        return checkNPL(testQueue.m_heap);
    }
    // checkLeftistProperty: Helper. Checks if leftist property is mainted for each node
    bool checkLeftistProperty(Task* c) {
        if (c == nullptr) {
            return true;
        }
        // Compute left crop npl and right crop npl if the nodes exist
        int leftTaskNPL = -1, rightTaskNPL = -1;
        if (c->m_left != nullptr) {
            leftTaskNPL = c->m_left->m_npl;
        }
        if (c->m_right != nullptr) {
            rightTaskNPL = c->m_right->m_npl;
        }
        // Check if left NPL is greater than right NPL (must be true for leftist heap type)
        if (leftTaskNPL < rightTaskNPL) {
            return false;
        }
        return checkLeftistProperty(c->m_left) && checkLeftistProperty(c->m_right);
    }
    // testLeftistProperty: Tests a leftist heap preserves the property
    bool testLeftistProperty() {
        // Create queue with min heap type
        TaskQueue testQueue(priorityFn2, MINHEAP, LEFTIST, 10);
        // Populate TaskQueue
        populateTaskQueue(testQueue);
        // Run property check
        return checkLeftistProperty(testQueue.m_heap);
    }
    // collectTaskIDs: Helper. Store crops IDs inside vector
    void collectTaskIDs(vector<int> &vec, Task* c) {
        if (c == nullptr) {
            return;
        }
        // insert into the vector
        vec.push_back(c->m_taskID);
        // Get all IDs
        collectTaskIDs(vec, c->m_left);
        collectTaskIDs(vec, c->m_right);
    }
    // testPriorityChangeHeap: Test whether after changing the priority function a correct heap is rebuilt with the same data (nodes) and the different priority function.
    bool testPriorityChangeHeap() {
        // Create queue with min heap type
        TaskQueue testQueue(priorityFn2, MINHEAP, LEFTIST, 10);
        // Populate TaskQueue
        populateTaskQueue(testQueue);
        // Vector to store old crop IDs
        vector<int> oldTaskIDs;
        collectTaskIDs(oldTaskIDs, testQueue.m_heap);
        // Change priority function and heap type
        testQueue.setPriorityFn(priorityFn1, MAXHEAP);
        // Vector to store new crop IDs
        vector<int> newTaskIDs;
        collectTaskIDs(newTaskIDs, testQueue.m_heap);
        // Check if the crop IDs match
        for (unsigned int i = 0; i < oldTaskIDs.size(); i++) {
            bool found = false;
            for (unsigned int j = 0; j < newTaskIDs.size(); j++) {
                if (newTaskIDs[j] == oldTaskIDs[i]) {
                    found = true;
                }
            }
            // If IDs don't match, then fail
            if (found == false) {
                return false;
            }
        }
        // Check heap property
        return checkHeapProperty(testQueue.m_heap, testQueue.getPriorityFn(), testQueue.getHeapType());
    }
    // testMergeNormalAndEdgeQueues: Test merge of an empty queue (an edge case) with a normal queue.
    bool testMergeNormalAndEdgeQueues() {
        // lhs queue
        TaskQueue testQueue1(priorityFn2, MINHEAP, LEFTIST, 10);
        // rhs queue
        TaskQueue testQueue2(priorityFn2, MINHEAP, LEFTIST, 10);
        // Populate rhs queue
        populateTaskQueue(testQueue2);
        int rhsTotalTasks = testQueue2.numTasks();
        // Merge the two queues
        testQueue1.mergeWithQueue(testQueue2);
        // Check if rhs is empty
        if (testQueue2.numTasks() != 0) {
            return false;
        }
        // Check if lhs queue's total crops is equal to rhs queue's total crops pre-empty
        if (testQueue1.numTasks() != rhsTotalTasks) {
            return false;
        }
        // Check heap property
        return checkHeapProperty(testQueue1.m_heap, testQueue1.getPriorityFn(), testQueue1.getHeapType());
    }
    // testCopyConstructorNormalCase: Test the TaskQueue class copy constructor for a normal case.
    bool testCopyConstructorNormalCase() {
        // Create queue and populate it
        TaskQueue testQueue1(priorityFn2, MINHEAP, LEFTIST, 10);
        populateTaskQueue(testQueue1);
        // Create another empty queue and use copy constructor
        TaskQueue testQueue2(testQueue1);
        // Check if number of crops match
        if (testQueue2.numTasks() != testQueue1.numTasks()) {
            return false;
        }
        // Check if heap property is preserved
        if (checkHeapProperty(testQueue2.m_heap, testQueue2.getPriorityFn(), testQueue2.getHeapType()) == false) {
            return false;
        }
        // Check that deep copy is made
        if (testQueue1.m_heap == testQueue2.m_heap) {
            return false;
        }
        // Check that modification to one doesn't impact the other
        testQueue1.clear();
        if (testQueue2.m_heap == nullptr) {
            return false;
        }
        return true;
    }
    // testCopyConstructorEdgeCase: Test the TaskQueue class copy constructor for an edge case.
    bool testCopyConstructorEdgeCase() {
        // Create queues
        TaskQueue testQueue1(priorityFn2, MINHEAP, LEFTIST, 10);
        TaskQueue testQueue2(testQueue1);

        // Both should have zero crops
        if (testQueue1.numTasks() != 0 || testQueue2.numTasks() != 0) {
            return false;
        }

        // Both should have nullptr as root
        if (testQueue1.m_heap != nullptr || testQueue2.m_heap != nullptr) {
            return false;
        }

        // Heap property trivially holds for an empty heap
        if (checkHeapProperty(testQueue2.m_heap, testQueue2.getPriorityFn(), testQueue2.getHeapType()) == false) {
            return false;
        }
        return true;
    }
    // testAssignmentOperatorNormalCase: Test the TaskQueue class assignment operator for a normal case.
    bool testAssignmentOperatorNormalCase() {
        // Create two queues
        TaskQueue testQueue1(priorityFn2, MINHEAP, LEFTIST, 10);
        TaskQueue testQueue2(priorityFn2, MINHEAP, LEFTIST, 10);
        // Populate
        populateTaskQueue(testQueue1);
        // Populate other differently
        for (int i = 0; i < 10; i++) {
            Task c;
            testQueue2.insertTask(c);
        }
        // Do assignment
        testQueue2 = testQueue1;
        // Number of crops should match
        if (testQueue1.numTasks() != testQueue2.numTasks()) {
            return false;
        }
        // Heap property should be maintained
        if (checkHeapProperty(testQueue2.m_heap, testQueue2.getPriorityFn(), testQueue2.getHeapType()) == false) {
            return false;
        }
        // Check for deep copy
        if (testQueue2.m_heap == testQueue1.m_heap) {
            return false;
        }
        // Modification to one should not affect the other
        testQueue1.clear();
        if (testQueue2.m_heap == nullptr) {
            return false;
        }
        return true;
    } 
    // testAssignmentOperatorEdgeCase: Test the TaskQueue class assignment operator for an edge case.
    bool testAssignmentOperatorEdgeCase() {
        // Create queues
        TaskQueue testQueue1(priorityFn2, MINHEAP, LEFTIST, 10);
        TaskQueue testQueue2(priorityFn2, MINHEAP, LEFTIST, 10);
        // Populate queue 1
        populateTaskQueue(testQueue1);
        // Perform assignment
        testQueue1 = testQueue2;
        // Number of crops should be zero 
        if (testQueue1.numTasks() != 0) {
            return false;
        }
        // Heap should be empty
        if (testQueue1.m_heap != nullptr) {
            return false;
        }
        // Heap property should be maintained
        if (checkHeapProperty(testQueue1.m_heap, testQueue1.getPriorityFn(), testQueue1.getHeapType()) == false) {
            return false;
        }
        // TaskQueue 2 should be unaffected
        if (testQueue2.m_heap != nullptr || testQueue2.numTasks() != 0) {
            return false;
        }
        return true;
    }
    // testDequeueEmptyQueue: Test that attempting to dequeue an empty queue throws an out_of_range exception.
    bool testDequeueEmptyQueue() {
        // Create queue
        TaskQueue testQueue(priorityFn2, MINHEAP, LEFTIST, 10);
        // Attempt dequeue
        try {
            testQueue.getNextTask();
        // Catch exception
        } catch (const out_of_range&) {
            return true;
        }  
        return false;
    }
    // testDifferentPriorityQueueMerge: Test that attempting to merge queues with different priority functions throws a domain_error exception.
    bool testDifferentPriorityQueueMerge() {
        // Create two queues with different priority
        TaskQueue testQueue1(priorityFn2, MINHEAP, LEFTIST, 10);
        TaskQueue testQueue2(priorityFn1, MAXHEAP, LEFTIST, 10);
        // Populate queue
        populateTaskQueue(testQueue1);
        populateTaskQueue(testQueue2);
        // Attempt queue merge
        try {
            testQueue1.mergeWithQueue(testQueue2);
        // Catch exception
        } catch (const domain_error&) {
            return true;
        }
        return false;
    }
    // testDifferentStructureQueueMerge: Test that attempting to merging qeues with different structure throws a domain_error exception.
    bool testDifferentStructureQueueMerge() {
        // Create two queues with different structures
        TaskQueue testQueue1(priorityFn2, MINHEAP, LEFTIST, 10);
        TaskQueue testQueue2(priorityFn2, MINHEAP, SKEW, 10);
        // Populate queue
        populateTaskQueue(testQueue1);
        populateTaskQueue(testQueue2);
        // Attempy qeue merge
        try {
            testQueue1.mergeWithQueue(testQueue2);
        // catch exception
        } catch (const domain_error&) {
            return true;
        }
        return false;
    }
};

int main() {
    Tester t;

    cout << (t.testInsertNormalMinHeap() == true ? "testInsertNormalMinHeap PASSED" : "testInsertNormalMinHeap FAILED") << endl;
    cout << (t.testInsertNormalMaxHeap() == true ? "testInsertNormalMaxHeap PASSED" : "testInsertNormalMaxHeap FAILED") << endl;
    cout << (t.testRemoveNormalMinHeap() == true ? "testRemoveNormalMinHeap PASSED" : "testRemoveNormalMinHeap FAILED") << endl;
    cout << (t.testRemoveNormalMaxHeap() == true ? "testRemoveNormalMaxHeap PASSED" : "testRemoveNormalMaxHeap FAILED") << endl;
    cout << (t.testLeftistNPL() == true ? "testLeftistNPL PASSED" : "testLeftistNPL FAILED") << endl;
    cout << (t.testLeftistProperty() == true? "testLeftistProperty PASSED" : "testLeftistProperty FAILED") << endl;
    cout << (t.testPriorityChangeHeap() == true ? "testPriorityChangeHeap PASSED" : "testPriorityChangeHeap FAILED") << endl;
    cout << (t.testMergeNormalAndEdgeQueues() == true ? "testMergeNormalAndEdgeQueues PASSED" : "testMergeNormalAndEdgeQueues FAILED") << endl;
    cout << (t.testCopyConstructorNormalCase() == true ? "testCopyConstructorNormalCase PASSED" : "testCopyConstructorNormalCase FAILED") << endl;
    cout << (t.testCopyConstructorEdgeCase() == true ? "testCopyConstructorEdgeCase PASSED" : "testCopyConstructorEdgeCase FAILED") << endl;
    cout << (t.testAssignmentOperatorNormalCase() == true ? "testAssignmentOperatorNormalCase PASSED" : "testAssignmentOperatorNormalCase FAILED") << endl;
    cout << (t.testAssignmentOperatorEdgeCase() == true ? "testAssignmentOperatorEdgeCase PASSED" : "testAssignmentOperatorEdgeCase FAILED") << endl;
    cout << (t.testDequeueEmptyQueue() == true ? "testDequeueEmptyQueue PASSED" : "testDequeueEmptyQueue FAILED") << endl;
    cout << (t.testDifferentPriorityQueueMerge() == true ? "testDifferentPriorityQueueMerge PASSED" : "testDifferentPriorityQueueMerge FAILED") << endl;
    cout << (t.testDifferentStructureQueueMerge() == true ? "testDifferentStructureQueueMerge PASSED" : "testDifferentStructureQueueMerge FAILED") << endl;

}