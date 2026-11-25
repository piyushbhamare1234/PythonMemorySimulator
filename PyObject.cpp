#include "PyObject.h"

// Default constructor
PyObject::PyObject() {
    id = 0;
    name = "";
    size = 0;
    refCount = 0;
    status = "ACTIVE";
}

// Creates a new object, reference count starts at 1
PyObject::PyObject(int objId, string objName, int objSize) {
    id = objId;
    name = objName;
    size = objSize;
    refCount = 1;
    status = "ACTIVE";
}

// Used to rebuild an object from the database
PyObject::PyObject(int objId, string objName, int objSize, int count, string objStatus) {
    id = objId;
    name = objName;
    size = objSize;
    refCount = count;
    status = objStatus;
}

// Getters
int PyObject::getId() const { return id; }
string PyObject::getName() const { return name; }
int PyObject::getSize() const { return size; }
int PyObject::getRefCount() const { return refCount; }
string PyObject::getStatus() const { return status; }

// Setters
void PyObject::setRefCount(int count) { refCount = count; }
void PyObject::setStatus(string newStatus) { status = newStatus; }

// Increase the reference count by 1
void PyObject::addReference() {
    refCount++;
    status = "ACTIVE";
}

// Decrease the reference count by 1.
// If it reaches 0, mark the object as UNUSED and return true.
bool PyObject::removeReference() {
    if (refCount > 0) {
        refCount--;
    }
    if (refCount == 0) {
        status = "UNUSED";
        return true;
    }
    return false;
}

// Check if the object is unused
bool PyObject::isUnused() const {
    return status == "UNUSED";
}