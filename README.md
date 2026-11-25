# Python Memory Management Simulator (Using C++)

A web-based simulation of how Python manages memory, built as an OOP course project.

## About
This project simulates reference counting, garbage collection and memory
leak detection. It does not control Python's real memory. It only shows the
ideas using C++ classes.

## Technologies
- Backend: C++ (g++ from MSYS2)
- Database: SQLite (memory_simulator.db)
- Web server: cpp-httplib (httplib.h)
- Frontend: HTML and CSS (no JavaScript)

## Features
1. Create object (starts with reference count 1)
2. Add reference
3. Remove reference (count 0 makes the object UNUSED)
4. Run garbage collector
5. Memory usage (total, used, free, freed)
6. View all objects
7. Detect memory leak
8. Generate memory report

## Classes
MainController, ObjectManager, ReferenceManager, GarbageCollector,
LeakDetector, MemoryManager, PyObject, DatabaseManager, MemoryStats

## How to run
1. Compile sqlite3.c once: gcc -c sqlite3.c -o sqlite3.o
2. Compile the project:
   g++ main.cpp MainController.cpp ObjectManager.cpp ReferenceManager.cpp GarbageCollector.cpp LeakDetector.cpp MemoryManager.cpp DatabaseManager.cpp PyObject.cpp MemoryStats.cpp sqlite3.o -o simulator.exe -D_WIN32_WINNT=0x0A00 -lws2_32
3. Run: .\simulator.exe
4. Open http://localhost:8080 in the browser

## Database
Memory_Records: id, name, size, ref_count, status
Memory_Stats: id, total_memory, used_memory, free_memory, freed_memory,