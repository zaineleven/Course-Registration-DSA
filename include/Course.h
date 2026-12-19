// Course.h
// Module 2 (Course catalogue and graph) - Owner: Abdullah Ghaffar
// A course offering and its sections. Every section has a roster
// (LinkedList of student IDs) and a waitlist (Queue of student IDs).
#ifndef COURSE_H
#define COURSE_H

#include <string>
#include "LinkedList.h"
#include "Queue.h"

const int NUM_DAYS = 5;          // Monday .. Friday
const int FIRST_HOUR = 8;        // classes run 08:00 .. 18:00
const int LAST_HOUR = 18;

const char* dayName(int day);    // "Mon" .. "Fri", "-" for no day

class Section {
public:
    char letter;        // 'A', 'B', 'C'
    int capacity;
    int day1;           // 0..4
    int day2;           // 0..4, or -1 if the section meets once a week
    int startHour;      // 8..17
    int duration;       // hours, 1..3
    LinkedList<int> roster;
    Queue<int> waitlist;

    Section();
    void set(char letter, int capacity, int day1, int day2, int startHour, int duration);
    bool meetsOn(int day) const;
    bool isFull() const { return roster.size() >= capacity; }
    int seatsLeft() const { return capacity - roster.size(); }
    bool clashesWith(const Section& other) const;
    std::string timeString() const;   // e.g. "Mon/Wed 09:00-11:00"
};

class Course {
public:
    static const int MAX_SECTIONS = 3;

    std::string code;
    std::string title;
    int credits;
    int sectionCount;
    Section sections[MAX_SECTIONS];

    Course(const std::string& code, const std::string& title, int credits);
    Course(const Course&) = delete;
    Course& operator=(const Course&) = delete;

    Section* getSection(char letter);
    bool addSection(char letter, int capacity, int day1, int day2, int startHour, int duration);
    int totalEnrolled() const;
    int totalWaitlisted() const;
    int totalCapacity() const;
};

// Validates section timing values (used by the menu and the file loader).
bool validSectionTime(int day1, int day2, int startHour, int duration);

#endif
