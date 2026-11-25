#include "MemoryManager.h"

// Default: 1024 KB total memory
MemoryManager::MemoryManager() {
    totalMemory = 1024;
    usedMemory = 0;
    freedMemory = 0;
}

MemoryManager::MemoryManager(int total) {
    totalMemory = total;
    usedMemory = 0;
    freedMemory = 0;
}

// Check if the requested size fits in the free memory
bool MemoryManager::canAllocate(int size) const {
    return size > 0 && size <= getFreeMemory();
}

// Give memory to a new object
bool MemoryManager::allocate(int size) {
    if (!canAllocate(size)) {
        return false;
    }
    usedMemory += size;
    return true;
}

// Take memory back when an object is removed
void MemoryManager::release(int size) {
    usedMemory -= size;
    if (usedMemory < 0) {
        usedMemory = 0;
    }
    freedMemory += size;
}

int MemoryManager::getTotalMemory() const { return totalMemory; }
int MemoryManager::getUsedMemory() const { return usedMemory; }
int MemoryManager::getFreeMemory() const { return totalMemory - usedMemory; }
int MemoryManager::getFreedMemory() const { return freedMemory; }

void MemoryManager::setUsedMemory(int used) { usedMemory = used; }
void MemoryManager::setFreedMemory(int freed) { freedMemory = freed; }

// Create a MemoryStats object with the current numbers
MemoryStats MemoryManager::getStats(int totalObjects) const {
    MemoryStats stats(totalMemory, usedMemory, getFreeMemory(), freedMemory, totalObjects);
    return stats;
}