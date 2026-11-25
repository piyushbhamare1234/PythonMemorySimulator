#include "GarbageCollector.h"

GarbageCollector::GarbageCollector(ObjectManager* om, MemoryManager* mm, DatabaseManager* dbm) {
    objectManager = om;
    memory = mm;
    database = dbm;
    lastRemovedCount = 0;
    lastFreedMemory = 0;
    lastLog = "";
}

// Remove all UNUSED objects and free their memory
string GarbageCollector::runGarbageCollector() {
    vector<PyObject>& list = objectManager->getObjects();

    lastRemovedCount = 0;
    lastFreedMemory = 0;
    lastLog = "";

    // go through the list; erase() moves items, so only move i when nothing is removed
    int i = 0;
    while (i < list.size()) {
        if (list[i].isUnused()) {
            int size = list[i].getSize();

            lastLog += "Removed " + list[i].getName() + " (" + to_string(size) + " KB freed). ";
            memory->release(size);
            database->deleteObject(list[i].getId());

            list.erase(list.begin() + i);

            lastRemovedCount++;
            lastFreedMemory += size;
        } else {
            i++;
        }
    }

    if (lastRemovedCount == 0) {
        return "Garbage collector finished. No unused objects found.";
    }

    objectManager->saveStats();

    return "Garbage collector finished. Objects removed: " + to_string(lastRemovedCount) +
           ", memory freed: " + to_string(lastFreedMemory) + " KB.";
}

int GarbageCollector::getLastRemovedCount() const { return lastRemovedCount; }
int GarbageCollector::getLastFreedMemory() const { return lastFreedMemory; }
string GarbageCollector::getLastLog() const { return lastLog; }