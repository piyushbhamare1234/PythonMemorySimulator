#ifndef OBJECTMANAGER_H
#define OBJECTMANAGER_H

#include <string>
#include <vector>
#include "PyObject.h"
#include "MemoryManager.h"
#include "DatabaseManager.h"
using namespace std;

class ObjectManager {
private:
    vector<PyObject> objects;
    MemoryManager* memory;
    DatabaseManager* database;

public:
    ObjectManager(MemoryManager* mm, DatabaseManager* dbm);

    void loadFromDatabase();                      // load saved objects at startup
    string createObject(string name, int size);   // returns a result message
    PyObject* findObject(int id);                 // NULL if not found
    vector<PyObject>& getObjects();
    int getObjectCount() const;
    void saveStats();                             // save current memory stats to database
};

#endif