#include "httplib.h"
#include "MainController.h"
#include <iostream>
#include <fstream>
#include <sstream>

// ---------- small helper functions (only used in this file) ----------

// Replace special characters so user text cannot break the HTML page
static string escapeHtml(const string& text) {
    string result = "";
    for (int i = 0; i < text.length(); i++) {
        char c = text[i];
        if (c == '&') result += "&amp;";
        else if (c == '<') result += "&lt;";
        else if (c == '>') result += "&gt;";
        else if (c == '"') result += "&quot;";
        else if (c == '{') result += "&#123;";
        else result += c;
    }
    return result;
}

// Read a whole file into a string. Returns "" if the file is missing.
static string readFile(const string& path) {
    ifstream file(path.c_str());
    if (!file) {
        return "";
    }
    stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

// Replace every key (like {{MESSAGE}}) in the page with a value
static string replaceText(string page, const string& key, const string& value) {
    size_t pos = page.find(key);
    while (pos != string::npos) {
        page.replace(pos, key.length(), value);
        pos = page.find(key, pos + value.length());
    }
    return page;
}

// Convert text to a number. Returns -1 if the text is not a number.
static int toInt(const string& text) {
    try {
        return stoi(text);
    } catch (...) {
        return -1;
    }
}

// ---------- MainController ----------

// Create all objects and connect them with each other
MainController::MainController()
    : database(),
      memory(1024),
      objectManager(&memory, &database),
      referenceManager(&objectManager, &database),
      garbageCollector(&objectManager, &memory, &database),
      leakDetector(&objectManager, &memory) {

    database.openDatabase();
    database.createTables();
    objectManager.loadFromDatabase();   // restore old data from the database

    message = "";
    reportTitle = "";
    reportHtml = "";
}

// Four cards (total, used, free, freed) and a usage bar
string MainController::buildMemoryCards() {
    MemoryStats stats = memory.getStats(objectManager.getObjectCount());
    string html = "";

    html += "<div class=\"card\"><h3>Total Memory</h3><p>" + to_string(stats.getTotalMemory()) + " KB</p></div>";
    html += "<div class=\"card\"><h3>Used Memory</h3><p>" + to_string(stats.getUsedMemory()) + " KB</p></div>";
    html += "<div class=\"card\"><h3>Free Memory</h3><p>" + to_string(stats.getFreeMemory()) + " KB</p></div>";
    html += "<div class=\"card\"><h3>Freed by GC</h3><p>" + to_string(stats.getFreedMemory()) + " KB</p></div>";
    html += "<div class=\"card\"><h3>Total Objects</h3><p>" + to_string(stats.getTotalObjects()) + "</p></div>";

    html += "<div class=\"bar\"><div class=\"bar-fill\" style=\"width: " +
            to_string(stats.getUsedPercent()) + "%\"></div></div>";
    html += "<p class=\"bar-text\">" + to_string(stats.getUsedPercent()) + "% memory used</p>";

    return html;
}

// One table row for every object
string MainController::buildObjectsTable() {
    vector<PyObject>& list = objectManager.getObjects();

    if (list.size() == 0) {
        return "<p class=\"empty\">No objects yet. Create one using the form above.</p>";
    }

    string html = "<table>";
    html += "<tr><th>ID</th><th>Name</th><th>Size (KB)</th><th>Ref Count</th><th>Status</th></tr>";

    for (int i = 0; i < list.size(); i++) {
        PyObject& obj = list[i];
        string statusClass = obj.isUnused() ? "unused" : "active";

        html += "<tr>";
        html += "<td>" + to_string(obj.getId()) + "</td>";
        html += "<td>" + escapeHtml(obj.getName()) + "</td>";
        html += "<td>" + to_string(obj.getSize()) + "</td>";
        html += "<td>" + to_string(obj.getRefCount()) + "</td>";
        html += "<td class=\"" + statusClass + "\">" + obj.getStatus() + "</td>";
        html += "</tr>";
    }

    html += "</table>";
    return html;
}

// Box for leak report, GC log or memory report
string MainController::buildReportBox() {
    if (reportTitle == "") {
        return "";
    }
    return "<div class=\"report\"><h3>" + reportTitle + "</h3>" + reportHtml + "</div>";
}

// Green box for success, red box for errors
string MainController::buildMessageBox() {
    if (message == "") {
        return "";
    }
    string type = (message.substr(0, 5) == "Error") ? "error" : "success";
    return "<div class=\"message " + type + "\">" + escapeHtml(message) + "</div>";
}

// Read web/index.html and fill the placeholders
string MainController::renderPage() {
    string page = readFile("web/index.html");
    if (page == "") {
        return "web/index.html not found. Run the program from the project folder.";
    }

    page = replaceText(page, "{{MEMORY_CARDS}}", buildMemoryCards());
    page = replaceText(page, "{{MESSAGE}}", buildMessageBox());
    page = replaceText(page, "{{REPORT_BOX}}", buildReportBox());
    page = replaceText(page, "{{OBJECTS_TABLE}}", buildObjectsTable());

    // messages and reports are shown only once
    message = "";
    reportTitle = "";
    reportHtml = "";

    return page;
}

// Menu option 7: find suspicious objects
void MainController::showLeakReport() {
    int count = leakDetector.detectLeaks();
    vector<string> lines = leakDetector.getReportLines();

    reportTitle = "Memory Leak Report";
    if (count == 0) {
        reportHtml = "<p>No suspicious objects found.</p>";
    } else {
        reportHtml = "<p>Suspicious objects: " + to_string(count) + "</p><ul>";
        for (int i = 0; i < lines.size(); i++) {
            reportHtml += "<li>" + escapeHtml(lines[i]) + "</li>";
        }
        reportHtml += "</ul>";
    }
    message = "Leak detection finished.";
}

// Show what the garbage collector removed in its last run
void MainController::showGarbageLog() {
    if (garbageCollector.getLastRemovedCount() > 0) {
        reportTitle = "Garbage Collector Log";
        reportHtml = "<p>" + escapeHtml(garbageCollector.getLastLog()) + "</p>";
    }
}

// Menu option 8: final memory report
void MainController::showMemoryReport() {
    vector<PyObject>& list = objectManager.getObjects();
    int active = 0;
    int unused = 0;
    for (int i = 0; i < list.size(); i++) {
        if (list[i].isUnused()) {
            unused++;
        } else {
            active++;
        }
    }

    int suspicious = leakDetector.detectLeaks();
    MemoryStats stats = memory.getStats(list.size());

    reportTitle = "Final Memory Report";
    reportHtml  = "<p>Total Objects: " + to_string(stats.getTotalObjects()) + "<br>";
    reportHtml += "Active Objects: " + to_string(active) + "<br>";
    reportHtml += "Unused Objects: " + to_string(unused) + "<br>";
    reportHtml += "Total Memory: " + to_string(stats.getTotalMemory()) + " KB<br>";
    reportHtml += "Used Memory: " + to_string(stats.getUsedMemory()) + " KB<br>";
    reportHtml += "Free Memory: " + to_string(stats.getFreeMemory()) + " KB<br>";
    reportHtml += "Total Freed by GC: " + to_string(stats.getFreedMemory()) + " KB<br>";
    reportHtml += "Suspicious Objects: " + to_string(suspicious) + "</p>";

    objectManager.saveStats();   // keep this report in the database too
    message = "Report generated and saved in the database.";
}

// Set up all web routes and start the server
void MainController::run(int port) {
    httplib::Server server;

    // style.css is served from the web folder at /static/style.css
    server.set_mount_point("/static", "./web");

    // Home page
    server.Get("/", [this](const httplib::Request& req, httplib::Response& res) {
        res.set_content(renderPage(), "text/html");
    });

    // 1. Create object
    server.Post("/create", [this](const httplib::Request& req, httplib::Response& res) {
        string name = req.get_param_value("name");
        int size = toInt(req.get_param_value("size"));
        message = objectManager.createObject(name, size);
        res.set_redirect("/");
    });

    // 2. Add reference
    server.Post("/add", [this](const httplib::Request& req, httplib::Response& res) {
        int id = toInt(req.get_param_value("id"));
        message = referenceManager.addReference(id);
        res.set_redirect("/");
    });

    // 3. Remove reference
    server.Post("/remove", [this](const httplib::Request& req, httplib::Response& res) {
        int id = toInt(req.get_param_value("id"));
        message = referenceManager.removeReference(id);
        res.set_redirect("/");
    });

    // 4. Run garbage collector
    server.Post("/gc", [this](const httplib::Request& req, httplib::Response& res) {
        message = garbageCollector.runGarbageCollector();
        showGarbageLog();
        res.set_redirect("/");
    });

    // 7. Detect memory leak
    server.Post("/leak", [this](const httplib::Request& req, httplib::Response& res) {
        showLeakReport();
        res.set_redirect("/");
    });

    // 8. Generate memory report
    server.Post("/report", [this](const httplib::Request& req, httplib::Response& res) {
        showMemoryReport();
        res.set_redirect("/");
    });

    cout << "Server started. Open http://localhost:" << port << " in your browser." << endl;
    cout << "Press Ctrl+C to stop." << endl;

    if (!server.listen("localhost", port)) {
        cout << "Could not start the server. Port " << port << " may be in use." << endl;
    }
}