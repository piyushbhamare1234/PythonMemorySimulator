#ifndef GARBAGECOLLECTOR_H
#define GARBAGECOLLECTOR_H

#include <string>
#include "ObjectManager.h"
#include "MemoryManager.h"
#include "DatabaseManager.h"
using namespace std;

class GarbageCollector {
private:
    ObjectManager* objectManager;
    MemoryManager* memory;
    DatabaseManager* database;

    int lastRemovedCount;   // objects removed in the last run
    int lastFreedMemory;    // memory freed in the last run
    string lastLog;         // details of the last run

public:
    GarbageCollector(ObjectManager* om, MemoryManager* mm, DatabaseManager* dbm);

    string runGarbageCollector();   // returns a summary message

    int getLastRemovedCount() const;
    int getLastFreedMemory() const;
    string getLastLog() const;
};

#endif 