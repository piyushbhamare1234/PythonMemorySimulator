#ifndef PYOBJECT_H
#define PYOBJECT_H

#include <string>
using namespace std;

class PyObject {
private:
    int id;
    string name;
    int size;        // size in KB
    int refCount;    // number of references
    string status;   // ACTIVE or UNUSED

public:
    PyObject();
    PyObject(int objId, string objName, int objSize);
    PyObject(int objId, string objName, int objSize, int count, string objStatus);

    int getId() const;
    string getName() const;
    int getSize() const;
    int getRefCount() const;
    string getStatus() const;

    void setRefCount(int count);
    void setStatus(string newStatus);

    void addReference();
    bool removeReference();   // returns true if count becomes 0
    bool isUnused() const;
};

#endif