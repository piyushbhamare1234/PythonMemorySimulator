#include "ReferenceManager.h"

ReferenceManager::ReferenceManager(ObjectManager* om, DatabaseManager* dbm) {
    objectManager = om;
    database = dbm;
}

// Increase the reference count of an object
string ReferenceManager::addReference(int id) {
    PyObject* obj = objectManager->findObject(id);
    if (obj == NULL) {
        return "Error: object with ID " + to_string(id) + " not found.";
    }

    obj->addReference();
    database->saveObject(*obj);

    return "Reference added to '" + obj->getName() + "'. New reference count = "
           + to_string(obj->getRefCount()) + ".";
}

// Decrease the reference count of an object
string ReferenceManager::removeReference(int id) {
    PyObject* obj = objectManager->findObject(id);
    if (obj == NULL) {
        return "Error: object with ID " + to_string(id) + " not found.";
    }
    if (obj->getRefCount() == 0) {
        return "Error: '" + obj->getName() + "' already has 0 references.";
    }

    bool becameZero = obj->removeReference();
    database->saveObject(*obj);

    string message = "Reference removed from '" + obj->getName() +
                     "'. New reference count = " + to_string(obj->getRefCount()) + ".";
    if (becameZero) {
        message += " Object is now UNUSED.";
    }
    return message;
}