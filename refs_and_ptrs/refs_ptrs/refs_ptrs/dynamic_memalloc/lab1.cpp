#include <iostream>
#include <map>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstdint>
#include <stdexcept>
#include <cstdlib>


using namespace std;

// ========================================
// STEP 1: Memory Manager Class Definition
// ========================================

class MemoryManager {
private:
    // TODO: Define data structures to track memory allocations
    // Hint: Consider using a map to store address -> allocation info

    struct AllocationInfo {
        size_t size;
        // TODO: Add other useful tracking information
        bool isArray;
        string location;

        time_t timestamp;
        AllocationInfo(size_t s = 0, bool arr = false, const string& loc = "") : size(s), isArray(arr), location(loc), timestamp(time(nullptr)) {}
    };

    // TODO: Add member variables for tracking
    map<void*, AllocationInfo> allocations;

    size_t totalAllocations; // - Total allocations
    size_t totalDeallocations; // - Total deallocations    
    size_t currentAllocatedBytes; // - Current allocated bytes
    size_t peakAllocatedBytes; // - Peak allocated bytes
    size_t totalAllocatedBytes; // - totalAllocatedBytes

    ofstream logFile;

public:
    // TODO: Constructor
    MemoryManager(const string& filename = "memory_log.txt"): totalAllocations(0), totalDeallocations(0), currentAllocatedBytes(0), peakAllocatedBytes(0),
                     totalAllocatedBytes(0), logFile(filename, ios::app) {
        // TODO: Initialize tracking variables
        if (!logFile.is_open()){
            throw std::runtime_error("Failed to open file: " + filename);
        }
        //logFile << "Opened file: " << filename << '\n';// Log initialization
        logToFile("Opened file: " + filename);
    }

    // TODO: Destructor - should report any remaining leaks
    ~MemoryManager() {
        // TODO: Call reportLeaks() automatically
        reportLeaks();
        // printStatistics();
        printStatistics();
        if (logFile.is_open()){
            //logFile << "File closed!\n";
            logToFile("File closed!\n");
            logFile.close();
        }
    }

    // TODO: Method to allocate memory and track it
    void* allocateMemory(size_t size, bool isArray = false) {
        // Check if size is equal to zero
        if (size == 0) {
            //logFile << "Size must not be equal to zero!\n"; // log warning
            logToFile("Size must not be equal to zero!\n");
            return nullptr;
        }
        // TODO: Allocate memory using malloc
        void* ptr = malloc(size);

        if (ptr == nullptr) {
            //logFile << "Nullptr cannot be assigned!";// Log critical erro
            logToFile("Nullptr cannot be assigned!");
            throw std::bad_alloc();
        }

        // TODO: Track the allocation in your data structure
        allocations[ptr] = AllocationInfo(size, isArray, "Unknown");
        // TODO: Update statistics
        totalAllocations++;
        currentAllocatedBytes += size;
        totalAllocatedBytes += size;

        // Update peak Allocated Bytes
        if (peakAllocatedBytes < currentAllocatedBytes) {
            peakAllocatedBytes = currentAllocatedBytes;
        }
        
        string logMessage = "Allocated: " + to_string(size) + " bytes to: " +
            to_string(reinterpret_cast<uintptr_t>(ptr)) + (isArray? " [ARRAY]" : " [SINGLE]") + "\n";

        logToFile(logMessage);

        // TODO: Return the allocated pointer
        return ptr;
    }

    // TODO: Method to deallocate memory and update tracking
    void deallocateMemory(void* ptr, bool isArray = false) {
        // TODO: Check if ptr is valid and was allocated by this manager
        if (ptr == nullptr) {
            logToFile("Nullptr!");
            return;
        }


        // Check if allocation exists
        auto it = allocations.find(ptr);// Look up ptr in allocations
        
        // Check if pointing to an array
        if (it->second.isArray != isArray) {
            // Log error
            logToFile("ERROR!");
            // Print warning
            cout << "WARNING: new/delete[] || new[]/delete mismatch!" << endl;
        }

        if (it == allocations.end()) {
            
            logToFile("Memory allocation " + to_string(reinterpret_cast<uintptr_t>(ptr)) + " not found!"); // Log error
            
            cout << "WARNING: Memory allocation " + to_string(reinterpret_cast<uintptr_t>(ptr)) + " not found!" << endl;// Print warning
            
            return;// Return without calling free (this prevents double-free crashes and freeing untracked memory).
        }

        // TODO: Update statistics
        currentAllocatedBytes -= it->second.size;
        totalDeallocations++;

        // Log dealocation
        string logMessage = "Deallocated: " + to_string(it->second.size) + " bytes from: " +
            to_string(reinterpret_cast<uintptr_t>(ptr)) + (isArray ? " [ARRAY]" : " [SINGLE]") + "\n";
        logToFile(logMessage);
        
        // TODO: Remove from tracking data structure
        allocations.erase(it);// Erase entry from allocations

        // TODO: Free the memory using free()
        free(ptr);
    }

    // TODO: Method to allocate array and track it
    void* allocateArray(size_t size) {
        // TODO: Similar to allocateMemory but for arrays
        // TODO: Consider adding array-specific tracking
        
        return allocateMemory(size, true);
    }

    // TODO: Method to deallocate array
    void deallocateArray(void* ptr) {
        // TODO: Similar to deallocateMemory but for arrays
        deallocateMemory(ptr, true);
    }

    // ========================================
    // STEP 3: Leak Detection and Reporting
    // ========================================

    // TODO: Method to report memory leaks
    void reportLeaks() {
        // TODO: Check tracked allocations for unreleased memory
        int leakCount = 0;
        size_t totalLeakedBytes = 0;
        string logMsg;

        if (allocations.empty()) {
            cout << "No memory leaks detected!" << endl;
            logToFile("Memory allocation/deallocation was successful. No memory leaks detected!\n");
            return;
        }
         // Loop through every (address, AllocationInfo) pair in the map.
        for (const auto& pair : allocations) {
            void* address = pair.first;
            const AllocationInfo& info = pair.second;

            leakCount++;
            totalLeakedBytes += info.size;
            // TODO: Display detailed leak information
            cout << "Address: " << address << "\nSize (KB): " << info.size << "\nLocation: " << info.location << "\nArray or Single: " << info.isArray << "\nTimestamp: " << info.timestamp << endl;
        }
        // TODO: Show total leaked bytes, number of leaks
        logMsg = "Total number of leaks: " + to_string(leakCount) + " , total bytes: " + to_string(totalLeakedBytes) + " KB.";
        cout << logMsg << endl;

        // TODO: Optionally write to log file
        logToFile(logMsg);
    }

    // TODO: Method to get current statistics
    void printStatistics() {
        // TODO: Display current memory usage statistics

        // TODO: Show total allocations, deallocations, current usage

        cout << "\n-------- STATISTICS --------" << endl;
        cout << "Total Allocations: " << totalAllocations << endl;
        cout << "Total Deallocations: " << totalDeallocations << endl;
        cout << "Total Allocated Bytes: " << totalAllocatedBytes << endl;
        cout << "Current Allocated Bytes: " << currentAllocatedBytes << endl;
        cout << "Peak Allocated Bytes: " << peakAllocatedBytes << endl;

        // Calculate other statistics
        size_t averageAllocatedBytes = totalAllocatedBytes / totalAllocations;
        cout << "Average Allocated Bytes: " << ((totalAllocations > 0)? averageAllocatedBytes : 0) << endl;
    }

    // ========================================
    // STEP 4: Enhanced Debugging Information
    // ========================================

    // TODO: Method to log operations to file
    void logToFile(const string& message) {
        // TODO: Write memory operations to a log file with timestamps

        if (logFile.is_open()) {

            time_t now = time(nullptr);
            tm* local_time = localtime(&now);

            char buffer[26];

            strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", local_time);

            logFile << "[" << buffer << "] " << message << endl;

            logFile.flush();
        }
        else return;
    }
    
    // TODO: Method to validate memory integrity
    bool validateMemory() {
        // TODO: Check for corruption or inconsistencies
        // TODO: Return true if all memory is valid
        
        // Impossible error state: totalDeallocations > totalAllocations (can't have freed more blocks than were ever allocated)
        // sum of pair.second.size should equal currentAllocatedBytes

        size_t sumPair = 0;
        for (const auto& pair : allocations) {
            //void* ptr = pair.first;
            //const AllocationInfo& info = pair.second;
            sumPair += pair.second.size;
        }

        if ((totalAllocations >= totalDeallocations) && (sumPair == currentAllocatedBytes)) {
            cout << "Success" << endl;
            return true;
        }
        else {
            cout << "Error" << endl;
            return false;
        }
    }
};

// Global instance of MemoryManager
// TODO: Create global instance
MemoryManager* globalMemoryManager = nullptr;

static bool insideMemoryManager = false;

// ========================================
// STEP 2: Override Global New and Delete Operators
// ========================================

// TODO: Override global new operator
void* operator new(size_t size) {
    // TODO: Use globalMemoryManager->allocateMemory(size)

    if (globalMemoryManager != nullptr && !insideMemoryManager) {
        insideMemoryManager = true;
        void* newPtr = globalMemoryManager->allocateMemory(size, false);
        insideMemoryManager = false;
        return newPtr;
    }
    // TODO: Handle case where globalMemoryManager is null
    //else if(globalMemoryManager == nullptr || insideMemoryManager) {
    else return malloc(size);
}

// TODO: Override global delete operator
 void operator delete(void* ptr) noexcept {
     //operator delete(ptr);
     // TODO: Use globalMemoryManager->deallocateMemory(ptr)
     // TODO: Handle case where globalMemoryManager is null
     if (globalMemoryManager != nullptr && !insideMemoryManager) {
         insideMemoryManager = true;
         globalMemoryManager->deallocateMemory(ptr, false);
         insideMemoryManager = false;
     }
     //else if (globalMemoryManager == nullptr || insideMemoryManager) {
     else if (ptr) {
         free(ptr);
     }
 }
 void operator delete(void* ptr, size_t) noexcept {
     operator delete(ptr);
}

// TODO: Override global new[] operator for arrays
void* operator new[](size_t size) {
     // TODO: Use globalMemoryManager->allocateArray(size)
    if (globalMemoryManager != nullptr && !insideMemoryManager) {
        insideMemoryManager = true;
        void* newPtr = globalMemoryManager->allocateArray(size);
        insideMemoryManager = false;
        return newPtr;
    }
    else return malloc(size);

}

// TODO: Override global delete[] operator for arrays
void operator delete[](void* ptr) noexcept {
    // TODO: Use globalMemoryManager->deallocateArray(ptr)
    if (globalMemoryManager != nullptr && !insideMemoryManager) {
        insideMemoryManager = true;
        globalMemoryManager->deallocateArray(ptr);
        insideMemoryManager = false;
    }
    else if (ptr){
        free(ptr);
    }
}
void operator delete[](void* ptr, size_t) noexcept {
    operator delete[](ptr);
}
// ========================================
// STEP 5: Testing Framework
// ========================================

class MemoryManagerTester {
public:
    // TODO: Test basic allocation and deallocation
    static void testBasicOperations() {
        cout << "\n--- Testing Basic Operations ---" << endl;
        // TODO: Allocate some memory
        int* test1 = new int(45);
        // TODO: Deallocate it
        delete(test1);

        // TODO: Check that no leaks are reported
        globalMemoryManager->validateMemory();
    }

    // TODO: Test memory leak detection
    static void testLeakDetection() {
        cout << "\n--- Testing Leak Detection ---" << endl;
        // TODO: Intentionally create memory leaks
        int* test2 = new int(85);
        // TODO: Call reportLeaks() to verify detection
        globalMemoryManager->reportLeaks();
        delete(test2);
        //globalMemoryManager->reportLeaks();
    }

    // TODO: Test array operations
    static void testArrayOperations() {
        cout << "\n--- Testing Array Operations ---" << endl;
        // TODO: Test new[] and delete[] operations
        int* test3 = new int[5];
        for (int i = 0; i < 5; i++){
            test3[i] = i;
        }
        delete[](test3);
        

        float* test4 = new float[50];
        delete[](test4);

        char* test5 = new char[50];
        delete[](test5);

        globalMemoryManager->validateMemory();
        //globalMemoryManager->printStatistics();
    }

    // TODO: Test error conditions
    static void testErrorConditions() {
        cout << "\n--- Testing Error Conditions ---" << endl;

      
        // TODO: Test double deletion
        int* test6 = new int(5);
        delete(test6);
        delete(test6);
        
        int* test6_1 = new int(7);
        globalMemoryManager->deallocateMemory(test6_1);
        globalMemoryManager->deallocateMemory(test6_1);        
        // TODO: Test deletion of untracked memory
        void* test7 = malloc(sizeof(int));
        globalMemoryManager->deallocateMemory(test7);
        free(test7);
        // TODO: Test null pointer deletion
        int* test8 = nullptr;
        delete(test8);
    }

    // TODO: Run all tests
    static void runAllTests() {
        cout << "=== Memory Manager Test Suite ===" << endl;
        // TODO: Initialize global memory manager
        // TODO: Run each test method
        testBasicOperations();
        testArrayOperations();
        testLeakDetection();
        testErrorConditions();
        // TODO: Report final results
        globalMemoryManager->printStatistics();
        // TODO: Clean up
    }
};

// ========================================
// IMAGE PROCESSING SIMULATION (Scenario Context)
// ========================================

class ImageProcessor {
private:
    int width, height;
    unsigned char* imageData;

public:
    // TODO: Constructor that allocates image data
    ImageProcessor(int w, int h) {
        // TODO: Set width and height
        width = w;
        height = h;
        // TODO: Allocate memory for imageData (width * height * 3 for RGB)
        imageData = new unsigned char[width * height * 3];
        fillUpArray();
        cout << "Image data created!" << endl;
    }

    // TODO: Destructor that cleans up image data
    ~ImageProcessor() {
        // TODO: Delete imageData if allocated
        cout << "Deleting..." << endl;
        if (imageData){
            delete[](imageData);
            imageData = nullptr;
        }
        
    }

    void fillUpArray() {

        size_t len = width * height * 3;
        for (size_t i = 0; i < len; i++){
            imageData[i] = i % 256;
        }
    }

    // TODO: Method to process image (simulate work)
    void processImage() {
        // TODO: Simulate image processing work
        // TODO: Maybe allocate temporary buffers
        // TODO: Don't forget to clean up temporary allocations!
        
        unsigned char* arr1 = new unsigned char[width * height];
        unsigned char* arr2 = new unsigned char[width * height];
        unsigned char* arr3 = new unsigned char[width * height];

        size_t len = width * height;

        for (size_t i = 0; i < len; i++){
            arr1[i] = imageData[i*3];
            arr2[i] = imageData[i * 3 + 1];
            arr3[i] = imageData[i * 3 + 2];
        }

        delete[](arr1);
        delete[](arr2);
        delete[](arr3);
    }

    // TODO: Method to resize image (demonstrates reallocation)
    void resize(int newWidth, int newHeight) {
        // TODO: Allocate new buffer
        unsigned char* newBuffer = new unsigned char[newWidth * newHeight * 3];
        // TODO: Copy data if needed (simulate)
        size_t len = newWidth * newHeight * 3;
        for (size_t i = 0; i < len; i++){
            newBuffer[i] = i % 256;
        }
        // TODO: Delete old buffer
        delete[](imageData);
        imageData = newBuffer;
        // TODO: Update dimensions

        width = newWidth;
        height = newHeight;
    }
};

// ========================================
// MAIN FUNCTION
// ========================================

int main() {
    cout << "=== Memory Tracking and Management System ===" << endl;
    cout << "Image Processing Application Scenario" << endl;

    // TODO: Initialize global memory manager
    globalMemoryManager = new MemoryManager();

    cout << "\n--- Phase 1: Basic Memory Manager Testing ---" << endl;
    // TODO: Run basic tests
    /*int* val = new int(42);
    delete(val);
    
    char* val1 = new char[50];
    delete[](val1);

    int* val2 = new int(99);
    delete(val2);
    */
    cout << "\n--- Phase 2: Image Processing Simulation ---" << endl;
    // TODO: Create ImageProcessor instances
    // TODO: Perform various operations
    // TODO: Demonstrate memory tracking in action

    cout << "\n--- Phase 3: Comprehensive Testing ---" << endl;
    // TODO: Run full test suite

    MemoryManagerTester tester;
    tester.runAllTests();


    cout << "\n--- Phase 4: Final Memory Report ---" << endl;
    // TODO: Generate final memory usage report
    // TODO: Check for any remaining leaks

    // TODO: Clean up global memory manager
    // delete globalMemoryManager;


    MemoryManager* temp = globalMemoryManager;
    globalMemoryManager = nullptr;
    delete temp;

    delete globalMemoryManager;     // TODO: Clean up global memory manager
    globalMemoryManager = nullptr;
    
    cout << "\n=== Program Complete ===" << endl;
    
    return 0;
}

/*
IMPLEMENTATION GUIDE:

STEP 1 - Memory Manager Class:
□ Define AllocationInfo struct with size, timestamp, and other metadata
□ Use std::map<void*, AllocationInfo> to track allocations
□ Add counters for total allocations, deallocations, bytes used
□ Implement allocateMemory() and deallocateMemory() methods

STEP 2 - Global Operator Overrides:
□ Override operator new to use MemoryManager
□ Override operator delete to use MemoryManager
□ Override operator new[] and delete[] for arrays
□ Handle null pointer cases gracefully

STEP 3 - Leak Detection:
□ Implement reportLeaks() to show unfreed memory
□ Display useful information: address, size, allocation time
□ Count total leaked blocks and bytes
□ Optionally write detailed reports to log file

STEP 4 - Enhanced Debugging:
□ Add timestamps to track allocation timing
□ Implement file logging for persistent debugging
□ Add memory validation checks
□ Include stack trace information if possible

STEP 5 - Testing Framework:
□ Test basic allocation/deallocation cycles
□ Intentionally create leaks to verify detection
□ Test edge cases: double deletion, null pointers
□ Test array operations separately
□ Stress test with many allocations

SAFETY CONSIDERATIONS:
- Handle null pointers gracefully
- Prevent double deletion crashes
- Ensure thread safety if needed
- Validate memory before operations
- Clean up tracking data structures

SUCCESS CRITERIA:
- All allocations are properly tracked
- Leaks are accurately detected and reported
- No crashes from memory errors
- Clear, useful debugging information
- Comprehensive test coverage
*/