// RegistrationSystem.h
// The facade that ties every data structure together:
//   CourseGraph (directed graph + hash index) - prerequisites, plans, cycles
//   HashTable<code, Course*>                  - O(1) course lookup
//   AVLTree<Student*>                         - students by ID, O(log n)
//   Queue (in each Section)                   - waitlist of a full section
//   LinkedList                                - rosters, enrollments, history
//   Stack                                     - DFS / cycle path
//
// The member functions are implemented in three files, one per module:
//   src/CatalogManager.cpp      Module 2 - Abdullah Ghaffar
//   src/RegistrationSystem.cpp  Module 3 - Zain Abdullah
//   src/Persistence.cpp         Module 1 - Mahad Munir
#ifndef REGISTRATIONSYSTEM_H
#define REGISTRATIONSYSTEM_H

#include <string>
#include "AVLTree.h"
#include "HashTable.h"
#include "CourseGraph.h"
#include "Course.h"
#include "Student.h"

enum class EnrollStatus {
    ENROLLED,
    WAITLISTED,
    NO_STUDENT,
    NO_COURSE,
    NO_SECTION,
    ALREADY_ENROLLED,
    ALREADY_WAITLISTED,
    ALREADY_COMPLETED,
    MISSING_PREREQ,
    CREDIT_LIMIT,
    TIME_CLASH
};

const char* statusText(EnrollStatus status);

class RegistrationSystem {
public:
    static const int MIN_CREDITS = 3;
    static const int MAX_CREDITS = 24;
    static const int DEFAULT_MAX_CREDITS = 18;

private:
    CourseGraph graph;
    HashTable<std::string, Course*> catalog;
    AVLTree<Student*> students;
    std::string message;   // detail of the last operation, for the menu

    // ---- registration helpers (RegistrationSystem.cpp) ----
    EnrollStatus checkEligibility(Student* s, Course* c, Section* sec);
    void placeInSection(Student* s, Course* c, Section* sec);
    void promoteFromWaitlist(Course* c, Section* sec);
    void removeFromAllWaitlists(int studentId);

public:
    RegistrationSystem();
    ~RegistrationSystem();
    RegistrationSystem(const RegistrationSystem&) = delete;
    RegistrationSystem& operator=(const RegistrationSystem&) = delete;

    void clearAll();
    const std::string& lastMessage() const { return message; }

    // ---- Module 2: catalogue, prerequisites, planning (CatalogManager.cpp) ----
    bool addCourse(const std::string& code, const std::string& title, int credits);
    bool addSection(const std::string& code, char letter, int capacity,
                    int day1, int day2, int startHour, int duration);
    bool addPrerequisite(const std::string& pre, const std::string& course);
    bool removePrerequisite(const std::string& pre, const std::string& course);
    Course* findCourse(const std::string& code) const;
    void showCourse(const std::string& code) const;
    void listCourses() const;
    bool printTopologicalOrder();
    bool printCurriculumPlan(int maxCreditsPerSemester);
    bool printStudentPlan(int studentId);
    bool findCycle(LinkedList<std::string>& cycle) const;
    int courseCount() const { return graph.size(); }
    int prerequisiteCount() const { return graph.edges(); }
    const CourseGraph& getGraph() const { return graph; }

    // ---- Module 3: students and registration (RegistrationSystem.cpp) ----
    bool addStudent(int id, const std::string& name, int maxCredits);
    bool removeStudent(int id);
    Student* findStudent(int id) const;
    void showStudent(int id) const;
    void listStudents(int limit) const;
    bool markCompleted(int id, const std::string& code);
    EnrollStatus enroll(int id, const std::string& code, char section);
    bool drop(int id, const std::string& code);
    bool leaveWaitlist(int id, const std::string& code, char section);
    void showRoster(const std::string& code, char section);
    void showTimetable(int id) const;
    void printStatistics() const;
    int studentCount() const { return students.size(); }
    int studentTreeHeight() const { return students.getHeight(); }

    // ---- Module 1: file persistence (Persistence.cpp) ----
    bool loadFromFolder(const std::string& folder);
    bool saveToFolder(const std::string& folder);
};

#endif
