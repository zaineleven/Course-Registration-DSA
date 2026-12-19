// Course.cpp
// Module 2 (Course catalogue and graph) - Owner: Abdullah Ghaffar
#include "Course.h"

const char* dayName(int day) {
    static const char* names[NUM_DAYS] = {"Mon", "Tue", "Wed", "Thu", "Fri"};
    if (day < 0 || day >= NUM_DAYS) return "-";
    return names[day];
}

bool validSectionTime(int day1, int day2, int startHour, int duration) {
    if (day1 < 0 || day1 >= NUM_DAYS) return false;
    if (day2 < -1 || day2 >= NUM_DAYS || day2 == day1) return false;
    if (duration < 1 || duration > 3) return false;
    if (startHour < FIRST_HOUR || startHour + duration > LAST_HOUR) return false;
    return true;
}

static std::string twoDigits(int n) {
    std::string s;
    s += (char)('0' + (n / 10) % 10);
    s += (char)('0' + n % 10);
    return s;
}

// ---------------- Section ----------------

Section::Section() : letter('A'), capacity(0), day1(0), day2(-1), startHour(FIRST_HOUR), duration(1) {}

void Section::set(char l, int cap, int d1, int d2, int start, int dur) {
    letter = l;
    capacity = cap;
    day1 = d1;
    day2 = d2;
    startHour = start;
    duration = dur;
}

bool Section::meetsOn(int day) const {
    return day == day1 || (day2 != -1 && day == day2);
}

// Two sections clash if they share a day and their hours overlap.
// [s1, e1) and [s2, e2) overlap  <=>  s1 < e2 && s2 < e1.   O(1)
bool Section::clashesWith(const Section& other) const {
    bool sameDay = other.meetsOn(day1) || (day2 != -1 && other.meetsOn(day2));
    if (!sameDay) return false;
    int end = startHour + duration;
    int otherEnd = other.startHour + other.duration;
    return startHour < otherEnd && other.startHour < end;
}

std::string Section::timeString() const {
    std::string s;
    if (day2 == -1) {
        s = dayName(day1);
    } else {   // print the two days in week order
        s = dayName(day1 < day2 ? day1 : day2);
        s += "/";
        s += dayName(day1 < day2 ? day2 : day1);
    }
    s += " " + twoDigits(startHour) + ":00-" + twoDigits(startHour + duration) + ":00";
    return s;
}

// ---------------- Course ----------------

Course::Course(const std::string& c, const std::string& t, int cr)
    : code(c), title(t), credits(cr), sectionCount(0) {}

Section* Course::getSection(char letter) {
    for (int i = 0; i < sectionCount; i++)
        if (sections[i].letter == letter) return &sections[i];
    return nullptr;
}

bool Course::addSection(char letter, int capacity, int day1, int day2, int startHour, int duration) {
    if (sectionCount >= MAX_SECTIONS || getSection(letter) != nullptr) return false;
    if (capacity < 1 || !validSectionTime(day1, day2, startHour, duration)) return false;
    sections[sectionCount++].set(letter, capacity, day1, day2, startHour, duration);
    return true;
}

int Course::totalEnrolled() const {
    int sum = 0;
    for (int i = 0; i < sectionCount; i++) sum += sections[i].roster.size();
    return sum;
}

int Course::totalWaitlisted() const {
    int sum = 0;
    for (int i = 0; i < sectionCount; i++) sum += sections[i].waitlist.size();
    return sum;
}

int Course::totalCapacity() const {
    int sum = 0;
    for (int i = 0; i < sectionCount; i++) sum += sections[i].capacity;
    return sum;
}
