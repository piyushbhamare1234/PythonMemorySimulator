#include "DatabaseManager.h"
#include <iostream>

DatabaseManager::DatabaseManager() {
    db = NULL;
    dbName = "memory_simulator.db";
}

DatabaseManager::DatabaseManager(string fileName) {
    db = NULL;
    dbName = fileName;
}

// Destructor: close the database when the object is destroyed
DatabaseManager::~DatabaseManager() {
    closeDatabase();
}

// Open (or create) the database file
bool DatabaseManager::openDatabase() {
    int result = sqlite3_open(dbName.c_str(), &db);
    if (result != SQLITE_OK) {
        cout << "Could not open database: " << sqlite3_errmsg(db) << endl;
        return false;
    }
    return true;
}

void DatabaseManager::closeDatabase() {
    if (db != NULL) {
        sqlite3_close(db);
        db = NULL;
    }
}

// Run a SQL command that does not return rows
bool DatabaseManager::runQuery(const string& sql) {
    char* errorMessage = NULL;
    int result = sqlite3_exec(db, sql.c_str(), NULL, NULL, &errorMessage);
    if (result != SQLITE_OK) {
        cout << "SQL error: " << errorMessage << endl;
        sqlite3_free(errorMessage);
        return false;
    }
    return true;
}

// Create both tables if they do not exist yet
bool DatabaseManager::createTables() {
    string recordsTable =
        "CREATE TABLE IF NOT EXISTS Memory_Records ("
        "id INTEGER PRIMARY KEY, "
        "name TEXT, "
        "size INTEGER, "
        "ref_count INTEGER, "
        "status TEXT);";

    string statsTable =
        "CREATE TABLE IF NOT EXISTS Memory_Stats ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "total_memory INTEGER, "
        "used_memory INTEGER, "
        "free_memory INTEGER, "
        "freed_memory INTEGER, "
        "total_objects INTEGER, "
        "timestamp TEXT);";

    return runQuery(recordsTable) && runQuery(statsTable);
}

// Insert a new object, or update it if the id already exists
bool DatabaseManager::saveObject(const PyObject& obj) {
    string sql = "INSERT OR REPLACE INTO Memory_Records "
                 "(id, name, size, ref_count, status) VALUES (?, ?, ?, ?, ?);";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, NULL) != SQLITE_OK) {
        cout << "SQL error: " << sqlite3_errmsg(db) << endl;
        return false;
    }

    // fill the ? marks with real values
    sqlite3_bind_int(stmt, 1, obj.getId());
    sqlite3_bind_text(stmt, 2, obj.getName().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 3, obj.getSize());
    sqlite3_bind_int(stmt, 4, obj.getRefCount());
    sqlite3_bind_text(stmt, 5, obj.getStatus().c_str(), -1, SQLITE_TRANSIENT);

    bool ok = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);
    return ok;
}

// Remove an object record (used by the garbage collector)
bool DatabaseManager::deleteObject(int id) {
    string sql = "DELETE FROM Memory_Records WHERE id = " + to_string(id) + ";";
    return runQuery(sql);
}

// Read all objects from the database
vector<PyObject> DatabaseManager::loadAllObjects() {
    vector<PyObject> list;
    string sql = "SELECT id, name, size, ref_count, status "
                 "FROM Memory_Records ORDER BY id;";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, NULL) != SQLITE_OK) {
        cout << "SQL error: " << sqlite3_errmsg(db) << endl;
        return list;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        string name = (const char*)sqlite3_column_text(stmt, 1);
        int size = sqlite3_column_int(stmt, 2);
        int refCount = sqlite3_column_int(stmt, 3);
        string status = (const char*)sqlite3_column_text(stmt, 4);

        PyObject obj(id, name, size, refCount, status);
        list.push_back(obj);
    }

    sqlite3_finalize(stmt);
    return list;
}

// Next free id = highest id + 1 (starts from 1 for an empty table)
int DatabaseManager::getNextId() {
    string sql = "SELECT MAX(id) FROM Memory_Records;";
    sqlite3_stmt* stmt;
    int maxId = 0;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, NULL) == SQLITE_OK) {
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            maxId = sqlite3_column_int(stmt, 0);   // NULL becomes 0
        }
    }
    sqlite3_finalize(stmt);
    return maxId + 1;
}

// Save one statistics row (works like a history log)
bool DatabaseManager::saveStats(const MemoryStats& stats) {
    string sql = "INSERT INTO Memory_Stats "
                 "(total_memory, used_memory, free_memory, freed_memory, total_objects, timestamp) "
                 "VALUES (" +
                 to_string(stats.getTotalMemory()) + ", " +
                 to_string(stats.getUsedMemory()) + ", " +
                 to_string(stats.getFreeMemory()) + ", " +
                 to_string(stats.getFreedMemory()) + ", " +
                 to_string(stats.getTotalObjects()) + ", " +
                 "datetime('now', 'localtime'));";
    return runQuery(sql);
}

// Get the latest statistics row. If the table is empty, all values are 0.
MemoryStats DatabaseManager::loadLastStats() {
    MemoryStats stats;
    string sql = "SELECT total_memory, used_memory, free_memory, freed_memory, total_objects "
                 "FROM Memory_Stats ORDER BY id DESC LIMIT 1;";

    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, NULL) == SQLITE_OK) {
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            stats = MemoryStats(sqlite3_column_int(stmt, 0),
                                sqlite3_column_int(stmt, 1),
                                sqlite3_column_int(stmt, 2),
                                sqlite3_column_int(stmt, 3),
                                sqlite3_column_int(stmt, 4));
        }
    }
    sqlite3_finalize(stmt);
    return stats;
}