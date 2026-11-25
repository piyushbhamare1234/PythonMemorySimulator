#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <string>
#include <vector>
#include "sqlite3.h"
#include "PyObject.h"
#include "MemoryStats.h"
using namespace std;

class DatabaseManager {
private:
    sqlite3* db;
    string dbName;

    bool runQuery(const string& sql);   // runs a simple SQL command

public:
    DatabaseManager();
    DatabaseManager(string fileName);
    ~DatabaseManager();

    bool openDatabase();
    void closeDatabase();
    bool createTables();

    // Memory_Records table
    bool saveObject(const PyObject& obj);     // insert or update
    bool deleteObject(int id);
    vector<PyObject> loadAllObjects();
    int getNextId();

    // Memory_Stats table
    bool saveStats(const MemoryStats& stats);
    MemoryStats loadLastStats();
};

#endif