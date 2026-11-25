#include "LeakDetector.h"

LeakDetector::LeakDetector(ObjectManager* om, MemoryManager* mm) {
    objectManager = om;
    memory = mm;
    highRefLimit = 10;
    largePercent = 30;
}

// Check every object against the 3 rules
int LeakDetector::detectLeaks() {
    reportLines.clear();
    vector<PyObject>& list = objectManager->getObjects();

    for (int i = 0; i < list.size(); i++) {
        PyObject& obj = list[i];
        string reason = "";

        if (obj.isUnused()) {
            reason = "UNUSED but memory not freed (run garbage collector)";
        } else if (obj.getRefCount() >= highRefLimit) {
            reason = "Very high reference count";
        } else if (obj.getSize() * 100 >= memory->getTotalMemory() * largePercent) {
            reason = "Very large object";
        }

        if (reason != "") {
            string line = "ID " + to_string(obj.getId()) + " | " + obj.getName() +
                          " | " + to_string(obj.getSize()) + " KB | RefCount " +
                          to_string(obj.getRefCount()) + " | " + reason;
            reportLines.push_back(line);
        }
    }

    return reportLines.size();
}

vector<string> LeakDetector::getReportLines() const {
    return reportLines;
}