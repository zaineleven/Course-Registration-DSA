// CatalogManager.cpp
// Module 2 (Course catalogue and graph) - Owner: Abdullah Ghaffar
// RegistrationSystem functions for courses, sections, prerequisites,
// topological study plans and circular-prerequisite detection.
#include <iostream>
#include "RegistrationSystem.h"

using std::cout;
using std::string;

static string joinList(const LinkedList<string>& list, const string& sep) {
    string out;
    for (Node<string>* p = list.begin(); p != nullptr; p = p->next) {
        if (!out.empty()) out += sep;
        out += p->data;
    }
    return out;
}

static string padRight(const string& s, unsigned int width) {
    string out = s;
    if (out.size() > width) out = out.substr(0, width - 1) + "~";
    while (out.size() < width) out += ' ';
    return out;
}

// O(1) average: hash table lookup.
Course* RegistrationSystem::findCourse(const string& code) const {
    Course** c = catalog.get(code);
    return c == nullptr ? nullptr : *c;
}

bool RegistrationSystem::addCourse(const string& code, const string& title, int credits) {
    if (code.empty() || title.empty()) {
        message = "Course code and title cannot be empty.";
        return false;
    }
    if (credits < 1 || credits > 6) {
        message = "Credit hours must be between 1 and 6.";
        return false;
    }
    if (catalog.contains(code)) {
        message = "Course " + code + " already exists (duplicate code).";
        return false;
    }
    Course* c = new Course(code, title, credits);
    catalog.insert(code, c);
    graph.addCourse(code);
    message = "Course " + code + " added.";
    return true;
}

bool RegistrationSystem::addSection(const string& code, char letter, int capacity,
                                    int day1, int day2, int startHour, int duration) {
    Course* c = findCourse(code);
    if (c == nullptr) {
        message = "No course with code " + code + ".";
        return false;
    }
    if (letter < 'A' || letter > 'C') {
        message = "Section letter must be A, B or C.";
        return false;
    }
    if (c->getSection(letter) != nullptr) {
        message = string("Section ") + letter + " of " + code + " already exists.";
        return false;
    }
    if (c->sectionCount >= Course::MAX_SECTIONS) {
        message = code + " already has the maximum of 3 sections.";
        return false;
    }
    if (capacity < 1 || capacity > 500) {
        message = "Capacity must be between 1 and 500.";
        return false;
    }
    if (!validSectionTime(day1, day2, startHour, duration)) {
        message = "Invalid timing (days 0-4, start 8-17, 1-3 hours, ending by 18:00).";
        return false;
    }
    c->addSection(letter, capacity, day1, day2, startHour, duration);
    message = string("Section ") + letter + " added to " + code + " (" + c->getSection(letter)->timeString() + ").";
    return true;
}

bool RegistrationSystem::addPrerequisite(const string& pre, const string& course) {
    if (findCourse(pre) == nullptr || findCourse(course) == nullptr) {
        message = "Both courses must exist.";
        return false;
    }
    if (pre == course) {
        message = "A course cannot be its own prerequisite.";
        return false;
    }
    if (!graph.addPrerequisite(pre, course)) {
        message = pre + " is already a prerequisite of " + course + ".";
        return false;
    }
    message = pre + " is now a prerequisite of " + course + ".";
    LinkedList<string> cycle;
    if (graph.detectCycle(cycle))
        message += "\nWARNING: circular prerequisite created: " + joinList(cycle, " -> ") +
                   "\nStudy plans cannot be built until it is removed (option: remove prerequisite).";
    return true;
}

bool RegistrationSystem::removePrerequisite(const string& pre, const string& course) {
    if (!graph.removePrerequisite(pre, course)) {
        message = pre + " is not a prerequisite of " + course + ".";
        return false;
    }
    message = "Removed prerequisite " + pre + " -> " + course + ".";
    return true;
}

bool RegistrationSystem::findCycle(LinkedList<string>& cycle) const {
    return graph.detectCycle(cycle);
}

void RegistrationSystem::showCourse(const string& code) const {
    Course* c = findCourse(code);
    if (c == nullptr) {
        cout << "No course with code " << code << ".\n";
        return;
    }
    LinkedList<string> pre, next;
    graph.getPrerequisites(code, pre);
    graph.getDependents(code, next);
    cout << "\n" << c->code << " - " << c->title << " (" << c->credits << " credit hours)\n";
    cout << "  Prerequisites : " << (pre.isEmpty() ? "none" : joinList(pre, ", ")) << "\n";
    cout << "  Unlocks       : " << (next.isEmpty() ? "none" : joinList(next, ", ")) << "\n";
    if (c->sectionCount == 0) cout << "  No sections offered yet.\n";
    for (int i = 0; i < c->sectionCount; i++) {
        const Section& s = c->sections[i];
        cout << "  Section " << s.letter << "  " << padRight(s.timeString(), 22)
             << " enrolled " << s.roster.size() << "/" << s.capacity
             << "  waitlist " << s.waitlist.size() << (s.isFull() ? "  [FULL]" : "") << "\n";
    }
}

// Lists courses in the order they were added (vertex order). O(V)
void RegistrationSystem::listCourses() const {
    if (graph.size() == 0) {
        cout << "No courses in the catalogue.\n";
        return;
    }
    cout << "\n" << padRight("Code", 8) << padRight("Title", 34) << padRight("Cr", 4)
         << padRight("Sec", 5) << padRight("Enrolled", 10) << padRight("Waitlist", 9) << "Prereqs\n";
    for (int v = 0; v < graph.size(); v++) {
        Course* c = findCourse(graph.codeAt(v));
        if (c == nullptr) continue;
        cout << padRight(c->code, 8) << padRight(c->title, 34) << padRight(std::to_string(c->credits), 4)
             << padRight(std::to_string(c->sectionCount), 5)
             << padRight(std::to_string(c->totalEnrolled()) + "/" + std::to_string(c->totalCapacity()), 10)
             << padRight(std::to_string(c->totalWaitlisted()), 9) << graph.inDegree(v) << "\n";
    }
    cout << graph.size() << " courses, " << graph.edges() << " prerequisite links.\n";
}

bool RegistrationSystem::printTopologicalOrder() {
    int n = graph.size();
    if (n == 0) {
        message = "No courses in the catalogue.";
        return false;
    }
    string* order = new string[n];
    bool ok = graph.topologicalSort(order);
    if (ok) {
        cout << "\nTopological order (every course appears after all its prerequisites):\n";
        for (int i = 0; i < n; i++) {
            cout << order[i] << (i + 1 < n ? "  " : "\n");
            if ((i + 1) % 10 == 0) cout << "\n";
        }
        message = "Topological sort complete.";
    } else {
        LinkedList<string> cycle;
        graph.detectCycle(cycle);
        message = "No valid order exists - circular prerequisite: " + joinList(cycle, " -> ");
    }
    delete[] order;
    return ok;
}

// Prints one plan using the semesterOf[] array filled by the graph.
static void printPlan(const RegistrationSystem& sys, const CourseGraph& g,
                      const int* semesterOf, int semesters) {
    for (int s = 1; s <= semesters; s++) {
        int load = 0;
        cout << "\n  Semester " << s << ":\n";
        for (int v = 0; v < g.size(); v++) {
            if (semesterOf[v] != s) continue;
            Course* c = sys.findCourse(g.codeAt(v));
            if (c == nullptr) continue;
            load += c->credits;
            cout << "    " << padRight(c->code, 8) << padRight(c->title, 34) << c->credits << " cr\n";
        }
        cout << "    Total: " << load << " credit hours\n";
    }
}

bool RegistrationSystem::printCurriculumPlan(int maxCreditsPerSemester) {
    int n = graph.size();
    if (n == 0) {
        message = "No courses in the catalogue.";
        return false;
    }
    bool* done = new bool[n];
    int* credits = new int[n];
    int* semesterOf = new int[n];
    for (int v = 0; v < n; v++) {
        done[v] = false;
        Course* c = findCourse(graph.codeAt(v));
        credits[v] = c == nullptr ? 0 : c->credits;
    }
    int semesters = graph.semesterPlan(done, credits, maxCreditsPerSemester, semesterOf);
    bool ok = semesters >= 0;
    if (ok) {
        cout << "\nFull degree plan (max " << maxCreditsPerSemester << " credit hours per semester):";
        printPlan(*this, graph, semesterOf, semesters);
        message = "Plan needs " + std::to_string(semesters) + " semesters.";
    } else {
        LinkedList<string> cycle;
        graph.detectCycle(cycle);
        message = "Cannot build a plan - circular prerequisite: " + joinList(cycle, " -> ");
    }
    delete[] done;
    delete[] credits;
    delete[] semesterOf;
    return ok;
}

// Personal plan: courses already completed or currently registered are
// treated as done, the rest is scheduled under the student's credit limit.
bool RegistrationSystem::printStudentPlan(int studentId) {
    Student* s = findStudent(studentId);
    if (s == nullptr) {
        message = "No student with ID " + std::to_string(studentId) + ".";
        return false;
    }
    int n = graph.size();
    if (n == 0) {
        message = "No courses in the catalogue.";
        return false;
    }
    bool* done = new bool[n];
    int* credits = new int[n];
    int* semesterOf = new int[n];
    int remaining = 0;
    for (int v = 0; v < n; v++) {
        const string& code = graph.codeAt(v);
        done[v] = s->hasCompleted(code) || s->isEnrolledIn(code);
        if (!done[v]) remaining++;
        Course* c = findCourse(code);
        credits[v] = c == nullptr ? 0 : c->credits;
    }
    int semesters = graph.semesterPlan(done, credits, s->maxCredits, semesterOf);
    bool ok = semesters >= 0;
    if (!ok) {
        LinkedList<string> cycle;
        graph.detectCycle(cycle);
        message = "Cannot build a plan - circular prerequisite: " + joinList(cycle, " -> ");
    } else if (remaining == 0) {
        message = s->name + " has completed or registered every course.";
    } else {
        cout << "\nStudy plan for " << s->name << " (" << s->id << "), "
             << s->completed.size() << " completed, " << s->enrolled.size()
             << " in progress, limit " << s->maxCredits << " cr/semester:";
        printPlan(*this, graph, semesterOf, semesters);
        message = std::to_string(remaining) + " courses left, " + std::to_string(semesters) + " more semesters.";
    }
    delete[] done;
    delete[] credits;
    delete[] semesterOf;
    return ok;
}
