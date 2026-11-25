#ifndef REFERENCEMANAGER_H
#define REFERENCEMANAGER_H

#include <string>
#include "ObjectManager.h"
#include "DatabaseManager.h"
using namespace std;

class ReferenceManager {
private:
    ObjectManager* objectManager;
    DatabaseManager* database;

public:
    ReferenceManager(ObjectManager* om, DatabaseManager* dbm);

    string addReference(int id);
    string removeReference(int id);
};

#endif