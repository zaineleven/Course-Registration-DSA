// Student.cpp
// Module 3 (Students and registration) - Owner: Zain Abdullah
#include "Student.h"

Student::Student(int i, const std::string& n, int maxCr)
    : id(i), name(n), maxCredits(maxCr), currentCredits(0) {}

bool Student::hasCompleted(const std::string& code) const {
    return completed.contains(code);
}

bool Student::isEnrolledIn(const std::string& code) const {
    return enrolled.contains(Enrollment(code, ' '));
}

Enrollment* Student::findEnrollment(const std::string& code) {
    return enrolled.find(Enrollment(code, ' '));
}
