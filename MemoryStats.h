#ifndef MEMORYSTATS_H
#define MEMORYSTATS_H

#include <iostream>
using namespace std;

class MemoryStats {
private:
    int totalMemory;
    int usedMemory;
    int freeMemory;
    int freedMemory;   // total memory freed by the garbage collector so far
    int totalObjects;

public:
    MemoryStats();
    MemoryStats(int total, int used, int freeMem, int freed, int objects);

    int getTotalMemory() const;
    int getUsedMemory() const;
    int getFreeMemory() const;
    int getFreedMemory() const;
    int getTotalObjects() const;

    int getUsedPercent() const;
    void display() const;
};

#endif