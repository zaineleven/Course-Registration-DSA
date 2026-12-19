// main.cpp
// Module 1 (Menu, validation, persistence) - Owner: Mahad Munir
// Menu-driven console interface for the Course Registration and
// Prerequisite Planner (CS216L project P6, group G08).
#include <iostream>
#include <string>
#include "RegistrationSystem.h"
#include "InputUtils.h"

using std::cout;
using std::string;

static string dataFolder = "data";   // folder used for load and save

static void report(const RegistrationSystem& sys, bool ok) {
    cout << (ok ? "  [OK] " : "  [!] ") << sys.lastMessage() << "\n";
}

static void printCycle(const LinkedList<string>& cycle) {
    for (Node<string>* p = cycle.begin(); p != nullptr; p = p->next)
        cout << p->data << (p->next ? " -> " : "\n");
}

// ---------------- sub-menus ----------------

static void courseMenu(RegistrationSystem& sys) {
    while (true) {
        cout << "\n--- Course catalogue ---\n"
             << " 1. Add course\n 2. Add section to a course\n 3. Add prerequisite\n"
             << " 4. Remove prerequisite\n 5. Search course by code (hash table)\n"
             << " 6. List all courses\n 0. Back\n";
        int choice = io::readInt("Choice: ", 0, 6);
        if (choice == 0) return;
        if (choice == 1) {
            string code = io::readCode("Course code (e.g. CS201): ");
            string title = io::readLine("Title: ");
            int credits = io::readInt("Credit hours (1-6): ", 1, 6);
            report(sys, sys.addCourse(code, title, credits));
        } else if (choice == 2) {
            string code = io::readCode("Course code: ");
            if (sys.findCourse(code) == nullptr) {
                cout << "  [!] No course with code " << code << ".\n";
                continue;
            }
            char letter = io::readSectionLetter("Section letter (A-C): ");
            int capacity = io::readInt("Capacity (1-500): ", 1, 500);
            cout << "  Days: 0=Mon 1=Tue 2=Wed 3=Thu 4=Fri\n";
            int day1 = io::readInt("First day (0-4): ", 0, 4);
            int day2 = io::readInt("Second day (0-4, or -1 for none): ", -1, 4);
            int start = io::readInt("Start hour (8-17): ", 8, 17);
            int duration = io::readInt("Duration in hours (1-3): ", 1, 3);
            report(sys, sys.addSection(code, letter, capacity, day1, day2, start, duration));
        } else if (choice == 3 || choice == 4) {
            string pre = io::readCode("Prerequisite course code: ");
            string course = io::readCode("Course that requires it: ");
            if (choice == 3) report(sys, sys.addPrerequisite(pre, course));
            else report(sys, sys.removePrerequisite(pre, course));
        } else if (choice == 5) {
            sys.showCourse(io::readCode("Course code: "));
        } else {
            sys.listCourses();
        }
    }
}

static void studentMenu(RegistrationSystem& sys) {
    while (true) {
        cout << "\n--- Students ---\n"
             << " 1. Add student\n 2. Remove student\n 3. Search student by ID (AVL tree)\n"
             << " 4. List students sorted by ID\n 5. Mark a course as completed\n 0. Back\n";
        int choice = io::readInt("Choice: ", 0, 5);
        if (choice == 0) return;
        if (choice == 1) {
            int id = io::readInt("Student ID: ", 1, 999999999);
            string name = io::readLine("Name: ");
            int limit = io::readInt("Credit-hour limit per semester (3-24, normal 18): ",
                                    RegistrationSystem::MIN_CREDITS, RegistrationSystem::MAX_CREDITS);
            report(sys, sys.addStudent(id, name, limit));
        } else if (choice == 2) {
            report(sys, sys.removeStudent(io::readInt("Student ID: ", 1, 999999999)));
        } else if (choice == 3) {
            sys.showStudent(io::readInt("Student ID: ", 1, 999999999));
        } else if (choice == 4) {
            sys.listStudents(io::readInt("How many to show (1-5000): ", 1, 5000));
        } else {
            int id = io::readInt("Student ID: ", 1, 999999999);
            report(sys, sys.markCompleted(id, io::readCode("Course code: ")));
        }
    }
}

static void registrationMenu(RegistrationSystem& sys) {
    while (true) {
        cout << "\n--- Registration ---\n"
             << " 1. Register student in a section\n 2. Drop a course\n 3. Leave a waitlist\n"
             << " 4. View section roster and waitlist\n 5. View student timetable\n 0. Back\n";
        int choice = io::readInt("Choice: ", 0, 5);
        if (choice == 0) return;
        if (choice == 1) {
            int id = io::readInt("Student ID: ", 1, 999999999);
            string code = io::readCode("Course code: ");
            char letter = io::readSectionLetter("Section (A-C): ");
            EnrollStatus st = sys.enroll(id, code, letter);
            bool ok = (st == EnrollStatus::ENROLLED || st == EnrollStatus::WAITLISTED);
            cout << (ok ? "  [OK] " : "  [!] ") << statusText(st) << "\n       " << sys.lastMessage() << "\n";
        } else if (choice == 2) {
            int id = io::readInt("Student ID: ", 1, 999999999);
            report(sys, sys.drop(id, io::readCode("Course code: ")));
        } else if (choice == 3) {
            int id = io::readInt("Student ID: ", 1, 999999999);
            string code = io::readCode("Course code: ");
            report(sys, sys.leaveWaitlist(id, code, io::readSectionLetter("Section (A-C): ")));
        } else if (choice == 4) {
            string code = io::readCode("Course code: ");
            sys.showRoster(code, io::readSectionLetter("Section (A-C): "));
        } else {
            sys.showTimetable(io::readInt("Student ID: ", 1, 999999999));
        }
    }
}

static void planningMenu(RegistrationSystem& sys) {
    while (true) {
        cout << "\n--- Planning and analysis ---\n"
             << " 1. Topological order of all courses (Kahn's algorithm)\n"
             << " 2. Semester-wise plan for the whole degree\n"
             << " 3. Personal semester plan for a student\n"
             << " 4. Detect circular prerequisites\n"
             << " 5. System statistics\n 0. Back\n";
        int choice = io::readInt("Choice: ", 0, 5);
        if (choice == 0) return;
        if (choice == 1) {
            report(sys, sys.printTopologicalOrder());
        } else if (choice == 2) {
            report(sys, sys.printCurriculumPlan(io::readInt("Max credit hours per semester (3-24): ", 3, 24)));
        } else if (choice == 3) {
            report(sys, sys.printStudentPlan(io::readInt("Student ID: ", 1, 999999999)));
        } else if (choice == 4) {
            LinkedList<string> cycle;
            if (sys.findCycle(cycle)) {
                cout << "  [!] Circular prerequisite found: ";
                printCycle(cycle);
            } else {
                cout << "  [OK] No circular prerequisites. The course graph is a DAG.\n";
            }
        } else {
            sys.printStatistics();
        }
    }
}

int main() {
    RegistrationSystem sys;
    cout << "==============================================\n"
         << "  Course Registration and Prerequisite Planner\n"
         << "  CS216L Data Structures Lab - Group G08 (P6)\n"
         << "==============================================\n";
    bool loaded = sys.loadFromFolder(dataFolder);
    cout << (loaded ? "" : "Starting with an empty system. ") << sys.lastMessage() << "\n";

    try {
        while (true) {
            cout << "\n===== Main menu =====\n"
                 << " 1. Course catalogue\n 2. Students\n 3. Registration\n 4. Planning and analysis\n"
                 << " 5. Save data\n 6. Load data from a folder\n 0. Save and exit\n";
            int choice = io::readInt("Choice: ", 0, 6);
            if (choice == 0) break;
            switch (choice) {
                case 1: courseMenu(sys); break;
                case 2: studentMenu(sys); break;
                case 3: registrationMenu(sys); break;
                case 4: planningMenu(sys); break;
                case 5: report(sys, sys.saveToFolder(dataFolder)); break;
                case 6: {
                    string folder = io::readLine("Folder containing courses.txt and students.txt: ");
                    bool ok = sys.loadFromFolder(folder);
                    if (ok) dataFolder = folder;   // later saves go to the same folder
                    report(sys, ok);
                    break;
                }
            }
        }
    } catch (const InputClosed&) {
        cout << "\nInput closed.\n";
    } catch (const char* error) {
        cout << "\nUnexpected error: " << error << "\n";
    }

    report(sys, sys.saveToFolder(dataFolder));
    cout << "Goodbye.\n";
    return 0;
}
