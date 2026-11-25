#ifndef MAINCONTROLLER_H
#define MAINCONTROLLER_H

#include <string>
#include "DatabaseManager.h"
#include "MemoryManager.h"
#include "ObjectManager.h"
#include "ReferenceManager.h"
#include "GarbageCollector.h"
#include "LeakDetector.h"
using namespace std;

class MainController {
private:
    // the order matters: later objects use the earlier ones
    DatabaseManager database;
    MemoryManager memory;
    ObjectManager objectManager;
    ReferenceManager referenceManager;
    GarbageCollector garbageCollector;
    LeakDetector leakDetector;

    // text shown once on the next page load
    string message;
    string reportTitle;
    string reportHtml;

    // helpers that build parts of the HTML page
    string buildMemoryCards();
    string buildObjectsTable();
    string buildReportBox();
    string buildMessageBox();
    string renderPage();

    // actions that fill reportTitle and reportHtml
    void showLeakReport();
    void showGarbageLog();
    void showMemoryReport();

public:
    MainController();
    void run(int port);   // starts the web server
};

#endif