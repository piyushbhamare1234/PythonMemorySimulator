#include "MemoryStats.h"

// Default constructor, everything starts at 0
MemoryStats::MemoryStats() {
    totalMemory = 0;
    usedMemory = 0;
    freeMemory = 0;
    freedMemory = 0;
    totalObjects = 0;
}

// Constructor with all values
MemoryStats::MemoryStats(int total, int used, int freeMem, int freed, int objects) {
    totalMemory = total;
    usedMemory = used;
    freeMemory = freeMem;
    freedMemory = freed;
    totalObjects = objects;
}

// Getters
int MemoryStats::getTotalMemory() const { return totalMemory; }
int MemoryStats::getUsedMemory() const { return usedMemory; }
int MemoryStats::getFreeMemory() const { return freeMemory; }
int MemoryStats::getFreedMemory() const { return freedMemory; }
int MemoryStats::getTotalObjects() const { return totalObjects; }

// Used memory as a percentage of total memory (for the usage bar)
int MemoryStats::getUsedPercent() const {
    if (totalMemory == 0) {
        return 0;
    }
    return (usedMemory * 100) / totalMemory;
}

// Print the statistics on the console
void MemoryStats::display() const {
    cout << "Total Memory : " << totalMemory << " KB" << endl;
    cout << "Used Memory  : " << usedMemory << " KB" << endl;
    cout << "Free Memory  : " << freeMemory << " KB" << endl;
    cout << "Freed Memory : " << freedMemory << " KB" << endl;
    cout << "Total Objects: " << totalObjects << endl;
}