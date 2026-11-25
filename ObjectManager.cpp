#include "ObjectManager.h"

ObjectManager::ObjectManager(MemoryManager* mm, DatabaseManager* dbm) {
    memory = mm;
    database = dbm;
}

// Load saved objects and memory numbers from the database
void ObjectManager::loadFromDatabase() {
    objects = database->loadAllObjects();

    // used memory = sum of sizes of all objects still in memory
    int used = 0;
    for (int i = 0; i < objects.size(); i++) {
        used += objects[i].getSize();
    }
    memory->setUsedMemory(used);

    // freed memory comes from the last saved stats
    MemoryStats last = database->loadLastStats();
    memory->setFreedMemory(last.getFreedMemory());
}

// Create a new object with reference count 1
string ObjectManager::createObject(string name, int size) {
    if (name == "") {
        return "Error: name cannot be empty.";
    }
    if (size <= 0) {
        return "Error: size must be greater than 0.";
    }
    if (!memory->allocate(size)) {
        return "Error: not enough free memory.";
    }

    int id = database->getNextId();
    PyObject obj(id, name, size);
    objects.push_back(obj);

    database->saveObject(obj);
    saveStats();

    return "Object '" + name + "' created successfully (ID " + to_string(id) + ").";
}

// Search an object by id
PyObject* ObjectManager::findObject(int id) {
    for (int i = 0; i < objects.size(); i++) {
        if (objects[i].getId() == id) {
            return &objects[i];
        }
    }
    return NULL;
}

vector<PyObject>& ObjectManager::getObjects() {
    return objects;
}

int ObjectManager::getObjectCount() const {
    return objects.size();
}

// Save a new row in Memory_Stats
void ObjectManager::saveStats() {
    database->saveStats(memory->getStats(objects.size()));
}