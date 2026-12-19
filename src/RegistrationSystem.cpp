// RegistrationSystem.cpp
// Module 3 (Students and registration) - Owner: Zain Abdullah
// Student records (AVL tree), enrolment rules (prerequisites, credit-hour
// limit, timetable clash), section waitlists (queue) and reports.
#include <iostream>
#include "RegistrationSystem.h"

using std::cout;
using std::string;

const char* statusText(EnrollStatus status) {
    switch (status) {
        case EnrollStatus::ENROLLED:           return "Enrolled successfully.";
        case EnrollStatus::WAITLISTED:         return "Section is full - added to the waitlist.";
        case EnrollStatus::NO_STUDENT:         return "No student with that ID.";
        case EnrollStatus::NO_COURSE:          return "No course with that code.";
        case EnrollStatus::NO_SECTION:         return "That course has no such section.";
        case EnrollStatus::ALREADY_ENROLLED:   return "Student is already registered in this course.";
        case EnrollStatus::ALREADY_WAITLISTED: return "Student is already on this section's waitlist.";
        case EnrollStatus::ALREADY_COMPLETED:  return "Student has already completed this course.";
        case EnrollStatus::MISSING_PREREQ:     return "Prerequisite not completed.";
        case EnrollStatus::CREDIT_LIMIT:       return "Credit-hour limit would be exceeded.";
        case EnrollStatus::TIME_CLASH:         return "Timetable clash with a registered course.";
    }
    return "Unknown status.";
}

RegistrationSystem::RegistrationSystem() : graph(64), catalog(53) {}

RegistrationSystem::~RegistrationSystem() { clearAll(); }

// Frees every Student and Course object, then empties the structures.
void RegistrationSystem::clearAll() {
    students.inorder([](int, Student*& s) { delete s; });
    students.clear();
    catalog.forEach([](const string&, Course*& c) { delete c; });
    catalog.clear();
    graph.clear();
    message.clear();
}

// ---------------- student records ----------------

bool RegistrationSystem::addStudent(int id, const string& name, int maxCredits) {
    if (id <= 0) {
        message = "Student ID must be a positive number.";
        return false;
    }
    if (name.empty()) {
        message = "Name cannot be empty.";
        return false;
    }
    if (maxCredits < MIN_CREDITS || maxCredits > MAX_CREDITS) {
        message = "Credit limit must be between " + std::to_string(MIN_CREDITS) + " and " +
                  std::to_string(MAX_CREDITS) + ".";
        return false;
    }
    if (students.contains(id)) {
        message = "Student ID " + std::to_string(id) + " already exists (duplicate ID).";
        return false;
    }
    students.insert(id, new Student(id, name, maxCredits));
    message = "Student " + std::to_string(id) + " added.";
    return true;
}

// O(log n) AVL search.
Student* RegistrationSystem::findStudent(int id) const {
    Student** s = students.search(id);
    return s == nullptr ? nullptr : *s;
}

bool RegistrationSystem::removeStudent(int id) {
    Student* s = findStudent(id);
    if (s == nullptr) {
        message = "No student with ID " + std::to_string(id) + ".";
        return false;
    }
    removeFromAllWaitlists(id);
    while (!s->enrolled.isEmpty()) {
        string code = s->enrolled.begin()->data.code;
        drop(id, code);    // frees the seat and promotes the next waitlisted student
    }
    students.remove(id);
    delete s;
    message = "Student " + std::to_string(id) + " removed; seats released.";
    return true;
}

void RegistrationSystem::showStudent(int id) const {
    Student* s = findStudent(id);
    if (s == nullptr) {
        cout << "No student with ID " << id << ".\n";
        return;
    }
    cout << "\nStudent " << s->id << " - " << s->name << "\n";
    cout << "  Credit hours : " << s->currentCredits << " / " << s->maxCredits << "\n";
    cout << "  Completed (" << s->completed.size() << "): ";
    int k = 0;
    for (Node<string>* p = s->completed.begin(); p != nullptr; p = p->next, k++)
        cout << (k ? ", " : "") << p->data;
    cout << (k ? "\n" : "none\n");
    cout << "  Registered (" << s->enrolled.size() << "):\n";
    for (Node<Enrollment>* p = s->enrolled.begin(); p != nullptr; p = p->next) {
        Course* c = findCourse(p->data.code);
        if (c == nullptr) continue;
        Section* sec = c->getSection(p->data.section);
        cout << "    " << c->code << " " << p->data.section << "  " << c->title << " (" << c->credits << " cr)  "
             << (sec ? sec->timeString() : "") << "\n";
    }
    // Waitlists the student is in.
    bool any = false;
    catalog.forEach([&](const string&, Course* const& c) {
        for (int i = 0; i < c->sectionCount; i++) {
            int pos = c->sections[i].waitlist.positionOf(s->id);
            if (pos > 0) {
                if (!any) cout << "  Waitlisted:\n";
                any = true;
                cout << "    " << c->code << " " << c->sections[i].letter << "  position " << pos << "\n";
            }
        }
    });
}

// In-order AVL traversal = students sorted by ID.  O(n)
void RegistrationSystem::listStudents(int limit) const {
    if (students.isEmpty()) {
        cout << "No students.\n";
        return;
    }
    int shown = 0;
    students.inorder([&](int, Student* const& s) {
        if (shown >= limit) return;
        cout << "  " << s->id << "  " << s->name;
        for (unsigned int i = s->name.size(); i < 26; i++) cout << ' ';
        cout << " completed " << s->completed.size() << ", registered " << s->enrolled.size()
             << " (" << s->currentCredits << "/" << s->maxCredits << " cr)\n";
        shown++;
    });
    cout << "Showing " << shown << " of " << students.size() << " students (sorted by ID).\n";
}

bool RegistrationSystem::markCompleted(int id, const string& code) {
    Student* s = findStudent(id);
    if (s == nullptr) {
        message = "No student with ID " + std::to_string(id) + ".";
        return false;
    }
    Course* c = findCourse(code);
    if (c == nullptr) {
        message = "No course with code " + code + ".";
        return false;
    }
    if (s->hasCompleted(code)) {
        message = s->name + " has already completed " + code + ".";
        return false;
    }
    Enrollment* e = s->findEnrollment(code);
    if (e != nullptr) {   // finishing a registered course frees its seat
        Section* sec = c->getSection(e->section);
        if (sec != nullptr) sec->roster.removeValue(id);
        s->currentCredits -= c->credits;
        s->enrolled.removeValue(Enrollment(code, ' '));
    }
    for (int i = 0; i < c->sectionCount; i++) c->sections[i].waitlist.removeValue(id);
    s->completed.pushBack(code);
    message = code + " marked as completed for " + s->name + ".";
    return true;
}

// ---------------- enrolment ----------------

// All rules except seat availability. Sets "message" with the reason.
// Cost: O(P * C) for prerequisites (P prereqs, C completed courses)
//     + O(E) for the clash check (E current registrations).
EnrollStatus RegistrationSystem::checkEligibility(Student* s, Course* c, Section* sec) {
    if (s->isEnrolledIn(c->code)) {
        message = s->name + " is already registered in " + c->code + ".";
        return EnrollStatus::ALREADY_ENROLLED;
    }
    if (s->hasCompleted(c->code)) {
        message = s->name + " has already completed " + c->code + ".";
        return EnrollStatus::ALREADY_COMPLETED;
    }
    LinkedList<string> prereqs;
    graph.getPrerequisites(c->code, prereqs);
    for (Node<string>* p = prereqs.begin(); p != nullptr; p = p->next) {
        if (!s->hasCompleted(p->data)) {
            message = c->code + " requires " + p->data + ", which " + s->name + " has not completed.";
            return EnrollStatus::MISSING_PREREQ;
        }
    }
    if (s->currentCredits + c->credits > s->maxCredits) {
        message = "Credit limit: " + std::to_string(s->currentCredits) + " + " + std::to_string(c->credits) +
                  " would exceed " + std::to_string(s->maxCredits) + " credit hours.";
        return EnrollStatus::CREDIT_LIMIT;
    }
    for (Node<Enrollment>* p = s->enrolled.begin(); p != nullptr; p = p->next) {
        Course* other = findCourse(p->data.code);
        if (other == nullptr) continue;
        Section* otherSec = other->getSection(p->data.section);
        if (otherSec != nullptr && sec->clashesWith(*otherSec)) {
            message = string("Timetable clash: ") + c->code + " " + sec->letter + " (" + sec->timeString() +
                      ") overlaps " + other->code + " " + otherSec->letter + " (" + otherSec->timeString() + ").";
            return EnrollStatus::TIME_CLASH;
        }
    }
    return EnrollStatus::ENROLLED;
}

void RegistrationSystem::placeInSection(Student* s, Course* c, Section* sec) {
    sec->roster.pushBack(s->id);
    s->enrolled.pushBack(Enrollment(c->code, sec->letter));
    s->currentCredits += c->credits;
    // Registered now, so leave any other waitlist of this course.
    for (int i = 0; i < c->sectionCount; i++) c->sections[i].waitlist.removeValue(s->id);
}

EnrollStatus RegistrationSystem::enroll(int id, const string& code, char letter) {
    Student* s = findStudent(id);
    if (s == nullptr) {
        message = "No student with ID " + std::to_string(id) + ".";
        return EnrollStatus::NO_STUDENT;
    }
    Course* c = findCourse(code);
    if (c == nullptr) {
        message = "No course with code " + code + ".";
        return EnrollStatus::NO_COURSE;
    }
    Section* sec = c->getSection(letter);
    if (sec == nullptr) {
        message = code + " has no section " + string(1, letter) + ".";
        return EnrollStatus::NO_SECTION;
    }
    EnrollStatus status = checkEligibility(s, c, sec);
    if (status != EnrollStatus::ENROLLED) return status;

    if (sec->isFull()) {
        if (sec->waitlist.contains(id)) {
            message = s->name + " is already waitlisted for " + code + " " + string(1, letter) +
                      " (position " + std::to_string(sec->waitlist.positionOf(id)) + ").";
            return EnrollStatus::ALREADY_WAITLISTED;
        }
        sec->waitlist.enqueue(id);
        message = code + " " + string(1, letter) + " is full. " + s->name + " is #" +
                  std::to_string(sec->waitlist.size()) + " on the waitlist.";
        return EnrollStatus::WAITLISTED;
    }
    placeInSection(s, c, sec);
    message = s->name + " registered in " + code + " " + string(1, letter) + " (" + sec->timeString() + ").";
    return EnrollStatus::ENROLLED;
}

// A seat became free: the first waitlisted student who is still eligible
// gets it automatically. Students who are no longer eligible (credit limit,
// new clash, removed) are skipped and leave the queue.
void RegistrationSystem::promoteFromWaitlist(Course* c, Section* sec) {
    string saved = message;
    string note;
    while (!sec->isFull() && !sec->waitlist.isEmpty()) {
        int nextId = sec->waitlist.dequeue();
        Student* next = findStudent(nextId);
        if (next == nullptr) continue;
        if (checkEligibility(next, c, sec) == EnrollStatus::ENROLLED) {
            placeInSection(next, c, sec);
            note += "\nWaitlist: " + next->name + " (" + std::to_string(nextId) + ") was automatically registered in " +
                    c->code + " " + string(1, sec->letter) + ".";
        } else {
            note += "\nWaitlist: skipped " + std::to_string(nextId) + " - " + message;
        }
    }
    message = saved + note;
}

bool RegistrationSystem::drop(int id, const string& code) {
    Student* s = findStudent(id);
    if (s == nullptr) {
        message = "No student with ID " + std::to_string(id) + ".";
        return false;
    }
    Course* c = findCourse(code);
    if (c == nullptr) {
        message = "No course with code " + code + ".";
        return false;
    }
    Enrollment* e = s->findEnrollment(code);
    if (e == nullptr) {
        message = s->name + " is not registered in " + code + ".";
        return false;
    }
    Section* sec = c->getSection(e->section);
    s->currentCredits -= c->credits;
    s->enrolled.removeValue(Enrollment(code, ' '));
    message = s->name + " dropped " + code + ".";
    if (sec != nullptr) {
        sec->roster.removeValue(id);
        promoteFromWaitlist(c, sec);
    }
    return true;
}

bool RegistrationSystem::leaveWaitlist(int id, const string& code, char letter) {
    Course* c = findCourse(code);
    Section* sec = c == nullptr ? nullptr : c->getSection(letter);
    if (sec == nullptr || !sec->waitlist.removeValue(id)) {
        message = "Student " + std::to_string(id) + " is not on that waitlist.";
        return false;
    }
    message = "Student " + std::to_string(id) + " left the waitlist of " + code + " " + string(1, letter) + ".";
    return true;
}

void RegistrationSystem::removeFromAllWaitlists(int studentId) {
    catalog.forEach([&](const string&, Course*& c) {
        for (int i = 0; i < c->sectionCount; i++)
            while (c->sections[i].waitlist.removeValue(studentId)) {}
    });
}

// ---------------- reports ----------------

void RegistrationSystem::showRoster(const string& code, char letter) {
    Course* c = findCourse(code);
    Section* sec = c == nullptr ? nullptr : c->getSection(letter);
    if (sec == nullptr) {
        cout << "No such course/section.\n";
        return;
    }
    cout << "\n" << code << " " << letter << " - " << c->title << "  " << sec->timeString() << "\n";
    cout << "Enrolled " << sec->roster.size() << "/" << sec->capacity << ":\n";
    int k = 0;
    for (Node<int>* p = sec->roster.begin(); p != nullptr; p = p->next, k++) {
        Student* s = findStudent(p->data);
        cout << "  " << p->data << " " << (s ? s->name : "?") << (k % 2 ? "\n" : "\t\t");
    }
    if (k % 2) cout << "\n";
    cout << "Waitlist (" << sec->waitlist.size() << ", first come first served):\n";
    int pos = 1;
    for (Node<int>* p = sec->waitlist.begin(); p != nullptr; p = p->next, pos++) {
        Student* s = findStudent(p->data);
        cout << "  " << pos << ". " << p->data << " " << (s ? s->name : "?") << "\n";
    }
}

void RegistrationSystem::showTimetable(int id) const {
    Student* s = findStudent(id);
    if (s == nullptr) {
        cout << "No student with ID " << id << ".\n";
        return;
    }
    cout << "\nWeekly timetable of " << s->name << " (" << s->currentCredits << " credit hours)\n";
    for (int d = 0; d < NUM_DAYS; d++) {
        cout << "  " << dayName(d) << ": ";
        bool any = false;
        for (int h = FIRST_HOUR; h < LAST_HOUR; h++) {      // print in time order
            for (Node<Enrollment>* p = s->enrolled.begin(); p != nullptr; p = p->next) {
                Course* c = findCourse(p->data.code);
                Section* sec = c == nullptr ? nullptr : c->getSection(p->data.section);
                if (sec == nullptr || !sec->meetsOn(d) || sec->startHour != h) continue;
                cout << (any ? " | " : "") << h << ":00-" << h + sec->duration << ":00 " << c->code << " "
                     << sec->letter;
                any = true;
            }
        }
        cout << (any ? "\n" : "free\n");
    }
}

void RegistrationSystem::printStatistics() const {
    int enrolments = 0, waitlisted = 0, fullSections = 0, sections = 0;
    catalog.forEach([&](const string&, Course* const& c) {
        enrolments += c->totalEnrolled();
        waitlisted += c->totalWaitlisted();
        for (int i = 0; i < c->sectionCount; i++) {
            sections++;
            if (c->sections[i].isFull()) fullSections++;
        }
    });
    cout << "\n=== System statistics ===\n";
    cout << "  Students (AVL tree)      : " << students.size() << ", tree height " << students.getHeight() << "\n";
    cout << "  Courses (hash table)     : " << catalog.size() << " in " << catalog.getCapacity()
         << " buckets, longest chain " << catalog.longestChain() << "\n";
    cout << "  Prerequisite links       : " << graph.edges() << "\n";
    cout << "  Sections                 : " << sections << " (" << fullSections << " full)\n";
    cout << "  Registrations            : " << enrolments << "\n";
    cout << "  Waitlisted requests      : " << waitlisted << "\n";

    // Top 5 courses by registrations: 5 passes of selection over an array.
    int n = graph.size();
    if (n == 0) return;
    bool* picked = new bool[n];
    for (int v = 0; v < n; v++) picked[v] = false;
    cout << "  Most registered courses  :\n";
    for (int rank = 1; rank <= 5 && rank <= n; rank++) {
        int best = -1, bestCount = -1;
        for (int v = 0; v < n; v++) {
            if (picked[v]) continue;
            Course* c = findCourse(graph.codeAt(v));
            int cnt = c == nullptr ? 0 : c->totalEnrolled();
            if (cnt > bestCount) {
                best = v;
                bestCount = cnt;
            }
        }
        picked[best] = true;
        cout << "    " << rank << ". " << graph.codeAt(best) << " (" << bestCount << ")\n";
    }
    delete[] picked;
}
