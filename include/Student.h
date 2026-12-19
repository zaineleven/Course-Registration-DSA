// Student.h
// Module 3 (Students and registration) - Owner: Zain Abdullah
// A student record. Students live in an AVL tree keyed by student ID.
#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include "LinkedList.h"

// One current registration: course code + section letter.
// Two enrollments are "equal" when the course code matches, so
// LinkedList::find / removeValue can look one up by code alone.
struct Enrollment {
    std::string code;
    char section;

    Enrollment() : section('A') {}
    Enrollment(const std::string& c, char s) : code(c), section(s) {}
    bool operator==(const Enrollment& other) const { return code == other.code; }
};

class Student {
public:
    int id;
    std::string name;
    int maxCredits;          // credit-hour limit for one semester
    int currentCredits;      // credits currently registered
    LinkedList<std::string> completed;
    LinkedList<Enrollment> enrolled;

    Student(int id, const std::string& name, int maxCredits);
    Student(const Student&) = delete;
    Student& operator=(const Student&) = delete;

    bool hasCompleted(const std::string& code) const;
    bool isEnrolledIn(const std::string& code) const;
    Enrollment* findEnrollment(const std::string& code);
};

#endif
