#ifndef LEAKDETECTOR_H
#define LEAKDETECTOR_H

#include <string>
#include <vector>
#include "ObjectManager.h"
#include "MemoryManager.h"
using namespace std;

class LeakDetector {
private:
    ObjectManager* objectManager;
    MemoryManager* memory;

    int highRefLimit;       // reference count at or above this is suspicious
    int largePercent;       // size percent of total memory that counts as large

    vector<string> reportLines;   // one line per suspicious object

public:
    LeakDetector(ObjectManager* om, MemoryManager* mm);

    int detectLeaks();                    // fills the report, returns suspicious count
    vector<string> getReportLines() const;
};

#endif