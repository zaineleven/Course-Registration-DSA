// Persistence.cpp
// Module 1 (Menu, validation, persistence) - Owner: Mahad Munir
// Saves and loads the whole system as two pipe-separated text files.
//
// courses.txt
//   COURSE|code|title|credits
//   SECTION|code|letter|capacity|day1|day2|startHour|duration
//   PREREQ|prerequisiteCode|courseCode
// students.txt
//   STUDENT|id|name|maxCredits|completedCode1,completedCode2,...
//   ENROLL|id|code|letter          (re-checked with the normal rules)
//   WAITLIST|code|letter|id        (kept in queue order)
//
// Bad lines are skipped and counted, never crash the program.
#include <fstream>
#include "RegistrationSystem.h"
#include "InputUtils.h"

using std::string;

static string folderPath(const string& folder, const string& file) {
    if (folder.empty()) return file;
    char last = folder[folder.size() - 1];
    return (last == '/' || last == '\\') ? folder + file : folder + "/" + file;
}

bool RegistrationSystem::saveToFolder(const string& folder) {
    std::ofstream courses(folderPath(folder, "courses.txt"));
    std::ofstream studentsOut(folderPath(folder, "students.txt"));
    if (!courses || !studentsOut) {
        message = "Could not write to folder '" + folder + "'.";
        return false;
    }

    courses << "# COURSE|code|title|credits\n# SECTION|code|letter|capacity|day1|day2|start|duration\n"
            << "# PREREQ|prerequisite|course\n";
    for (int v = 0; v < graph.size(); v++) {
        Course* c = findCourse(graph.codeAt(v));
        if (c == nullptr) continue;
        courses << "COURSE|" << c->code << "|" << c->title << "|" << c->credits << "\n";
        for (int i = 0; i < c->sectionCount; i++) {
            const Section& s = c->sections[i];
            courses << "SECTION|" << c->code << "|" << s.letter << "|" << s.capacity << "|" << s.day1 << "|"
                    << s.day2 << "|" << s.startHour << "|" << s.duration << "\n";
        }
    }
    LinkedList<string> pre;
    for (int v = 0; v < graph.size(); v++) {
        graph.getPrerequisites(graph.codeAt(v), pre);
        for (Node<string>* p = pre.begin(); p != nullptr; p = p->next)
            courses << "PREREQ|" << p->data << "|" << graph.codeAt(v) << "\n";
    }

    studentsOut << "# STUDENT|id|name|maxCredits|completed,courses\n# ENROLL|id|code|section\n"
                << "# WAITLIST|code|section|id\n";
    students.inorder([&](int, Student* const& s) {
        studentsOut << "STUDENT|" << s->id << "|" << s->name << "|" << s->maxCredits << "|";
        bool first = true;
        for (Node<string>* p = s->completed.begin(); p != nullptr; p = p->next) {
            studentsOut << (first ? "" : ",") << p->data;
            first = false;
        }
        studentsOut << "\n";
    });
    int enrolCount = 0;
    students.inorder([&](int, Student* const& s) {
        for (Node<Enrollment>* p = s->enrolled.begin(); p != nullptr; p = p->next) {
            studentsOut << "ENROLL|" << s->id << "|" << p->data.code << "|" << p->data.section << "\n";
            enrolCount++;
        }
    });
    for (int v = 0; v < graph.size(); v++) {
        Course* c = findCourse(graph.codeAt(v));
        if (c == nullptr) continue;
        for (int i = 0; i < c->sectionCount; i++)
            for (Node<int>* p = c->sections[i].waitlist.begin(); p != nullptr; p = p->next)
                studentsOut << "WAITLIST|" << c->code << "|" << c->sections[i].letter << "|" << p->data << "\n";
    }

    message = "Saved " + std::to_string(graph.size()) + " courses, " + std::to_string(students.size()) +
              " students and " + std::to_string(enrolCount) + " registrations to '" + folder + "'.";
    return true;
}

bool RegistrationSystem::loadFromFolder(const string& folder) {
    std::ifstream courses(folderPath(folder, "courses.txt"));
    std::ifstream studentsIn(folderPath(folder, "students.txt"));
    if (!courses || !studentsIn) {
        message = "Data files not found in '" + folder + "' (need courses.txt and students.txt).";
        return false;
    }
    clearAll();

    const int MAXP = 10;
    string parts[MAXP];
    string line;
    int skipped = 0, prereqs = 0, enrolled = 0, waitlisted = 0, rejected = 0;

    while (std::getline(courses, line)) {
        line = io::trim(line);
        if (line.empty() || line[0] == '#') continue;
        int n = io::splitLine(line, '|', parts, MAXP);
        int a, b, c, d, e, f;
        bool ok = false;
        if (parts[0] == "COURSE" && n == 4 && io::parseInt(parts[3], a)) {
            ok = addCourse(io::toUpper(parts[1]), parts[2], a);
        } else if (parts[0] == "SECTION" && n == 8 && parts[2].size() == 1 && io::parseInt(parts[3], b) &&
                   io::parseInt(parts[4], c) && io::parseInt(parts[5], d) && io::parseInt(parts[6], e) &&
                   io::parseInt(parts[7], f)) {
            ok = addSection(io::toUpper(parts[1]), io::toUpper(parts[2])[0], b, c, d, e, f);
        } else if (parts[0] == "PREREQ" && n == 3) {
            ok = graph.addPrerequisite(io::toUpper(parts[1]), io::toUpper(parts[2]));
            if (ok) prereqs++;
        }
        if (!ok) skipped++;
    }

    while (std::getline(studentsIn, line)) {
        line = io::trim(line);
        if (line.empty() || line[0] == '#') continue;
        int n = io::splitLine(line, '|', parts, MAXP);
        int id, maxCr;
        bool ok = false;
        if (parts[0] == "STUDENT" && (n == 4 || n == 5) && io::parseInt(parts[1], id) && io::parseInt(parts[3], maxCr)) {
            ok = addStudent(id, parts[2], maxCr);
            if (ok && n == 5 && !parts[4].empty()) {
                Student* s = findStudent(id);
                int commas = 0;
                for (unsigned int i = 0; i < parts[4].size(); i++)
                    if (parts[4][i] == ',') commas++;
                string* codes = new string[commas + 1];
                int k = io::splitLine(parts[4], ',', codes, commas + 1);
                for (int i = 0; i < k; i++) {
                    string code = io::toUpper(codes[i]);
                    if (findCourse(code) != nullptr && !s->hasCompleted(code)) s->completed.pushBack(code);
                }
                delete[] codes;
            }
        } else if (parts[0] == "ENROLL" && n == 4 && io::parseInt(parts[1], id) && parts[3].size() == 1) {
            // Same rules as the menu: prerequisites, credit limit, clashes, seats.
            EnrollStatus st = enroll(id, io::toUpper(parts[2]), io::toUpper(parts[3])[0]);
            if (st == EnrollStatus::ENROLLED) enrolled++;
            else if (st == EnrollStatus::WAITLISTED) waitlisted++;
            else if (st != EnrollStatus::NO_STUDENT && st != EnrollStatus::NO_COURSE &&
                     st != EnrollStatus::NO_SECTION) rejected++;      // valid line, rule said no
            ok = (st != EnrollStatus::NO_STUDENT && st != EnrollStatus::NO_COURSE &&
                  st != EnrollStatus::NO_SECTION);
        } else if (parts[0] == "WAITLIST" && n == 4 && io::parseInt(parts[3], id) && parts[2].size() == 1) {
            Course* c = findCourse(io::toUpper(parts[1]));
            Section* sec = c == nullptr ? nullptr : c->getSection(io::toUpper(parts[2])[0]);
            Student* s = findStudent(id);
            if (sec != nullptr && s != nullptr && !s->isEnrolledIn(c->code) && !sec->waitlist.contains(id)) {
                sec->waitlist.enqueue(id);
                waitlisted++;
                ok = true;
            }
        }
        if (!ok) skipped++;
    }

    message = "Loaded " + std::to_string(graph.size()) + " courses, " + std::to_string(prereqs) +
              " prerequisites, " + std::to_string(students.size()) + " students, " + std::to_string(enrolled) +
              " registrations, " + std::to_string(waitlisted) + " waitlist entries";
    if (rejected > 0) message += ", " + std::to_string(rejected) + " registration requests refused by the rules";
    if (skipped > 0) message += " (" + std::to_string(skipped) + " invalid lines skipped)";
    message += ".";
    LinkedList<string> cycle;
    if (graph.detectCycle(cycle)) {
        message += "\nWARNING: the data contains a circular prerequisite: ";
        for (Node<string>* p = cycle.begin(); p != nullptr; p = p->next)
            message += p->data + (p->next ? " -> " : "");
    }
    return true;
}
