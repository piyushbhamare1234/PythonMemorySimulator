#ifndef MEMORYMANAGER_H
#define MEMORYMANAGER_H

#include "MemoryStats.h"

class MemoryManager {
private:
    int totalMemory;
    int usedMemory;
    int freedMemory;   // total memory released so far

public:
    MemoryManager();
    MemoryManager(int total);

    bool canAllocate(int size) const;
    bool allocate(int size);   // returns false if not enough memory
    void release(int size);

    int getTotalMemory() const;
    int getUsedMemory() const;
    int getFreeMemory() const;
    int getFreedMemory() const;

    // restore values from the database when the program starts
    void setUsedMemory(int used);
    void setFreedMemory(int freed);

    // builds a MemoryStats snapshot for display and saving
    MemoryStats getStats(int totalObjects) const;
};

#endif