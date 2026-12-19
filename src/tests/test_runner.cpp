// test_runner.cpp
// Automated test cases for the report (section "Test cases").
// Each module owner wrote the tests for their own module:
//   T01-T05 Mahad Munir      (linear structures, input validation, persistence)
//   T06-T10 Abdullah Ghaffar (hash table, graph, topological sort, cycles, clashes)
//   T11-T17 Zain Abdullah    (AVL tree, registration rules, waitlists, memory)
//
// Build (from the project root):
//   g++ -std=c++17 -static -Iinclude src/tests/test_runner.cpp src/Course.cpp src/CourseGraph.cpp
//       src/Student.cpp src/RegistrationSystem.cpp src/CatalogManager.cpp
//       src/Persistence.cpp src/InputUtils.cpp -o run_tests
// (-static matters on Windows/MinGW: with the shared libstdc++ DLL, memory
//  allocated inside the DLL bypasses the counter below.)
//
// The global operator new/delete below count every allocation, so each test
// can prove that all memory it allocated was released (no leaks).
#include <iostream>
#include <string>
#include <cstdlib>
#include <cmath>
#include "LinkedList.h"
#include "Queue.h"
#include "Stack.h"
#include "HashTable.h"
#include "AVLTree.h"
#include "CourseGraph.h"
#include "RegistrationSystem.h"
#include "InputUtils.h"

using std::cout;
using std::string;

// ---------------- allocation counter ----------------
static long liveAllocations = 0;

void* operator new(std::size_t size) {
    void* p = std::malloc(size == 0 ? 1 : size);
    if (p == nullptr) std::abort();
    liveAllocations++;
    return p;
}
void operator delete(void* p) noexcept {
    if (p == nullptr) return;
    liveAllocations--;
    std::free(p);
}
void operator delete(void* p, std::size_t) noexcept { operator delete(p); }

// ---------------- tiny test framework ----------------
static int passed = 0, failed = 0, checksInTest = 0, failsInTest = 0;

#define CHECK(cond)                                                              \
    do {                                                                         \
        checksInTest++;                                                          \
        if (!(cond)) {                                                           \
            failsInTest++;                                                       \
            cout << "      FAILED: " #cond "  (line " << __LINE__ << ")\n";      \
        }                                                                        \
    } while (0)

static void runTest(const char* id, const char* name, void (*test)()) {
    checksInTest = failsInTest = 0;
    long before = liveAllocations;
    test();
    long leaked = liveAllocations - before;
    if (leaked != 0) {
        failsInTest++;
        cout << "      FAILED: " << leaked << " allocations not freed\n";
    }
    bool ok = failsInTest == 0;
    (ok ? passed : failed)++;
    cout << (ok ? "[PASS] " : "[FAIL] ") << id << "  " << name << "  (" << checksInTest << " checks, leak "
         << leaked << ")\n";
}

// Builds a small catalogue used by several tests:
//   CS101 -> CS201 -> CS301,  MT101 -> CS301
static void buildSmallCatalogue(RegistrationSystem& sys) {
    sys.addCourse("CS101", "Programming", 3);
    sys.addCourse("CS201", "Data Structures", 3);
    sys.addCourse("CS301", "Algorithms", 3);
    sys.addCourse("MT101", "Calculus", 3);
    sys.addCourse("HU101", "English", 2);
    sys.addSection("CS101", 'A', 2, 0, 2, 8, 2);    // Mon/Wed 08-10, 2 seats
    sys.addSection("CS201", 'A', 30, 1, 3, 9, 2);   // Tue/Thu 09-11
    sys.addSection("CS301", 'A', 30, 4, -1, 10, 3); // Fri 10-13
    sys.addSection("MT101", 'A', 30, 0, -1, 9, 2);  // Mon 09-11 (clashes with CS101 A)
    sys.addSection("MT101", 'B', 30, 1, -1, 14, 2); // Tue 14-16
    sys.addSection("HU101", 'A', 30, 2, -1, 12, 1); // Wed 12-13
    sys.addPrerequisite("CS101", "CS201");
    sys.addPrerequisite("CS201", "CS301");
    sys.addPrerequisite("MT101", "CS301");
}

// ================= Module 1 - Mahad Munir =================

static void t01_linkedList() {
    LinkedList<int> list;
    CHECK(list.isEmpty());
    CHECK(!list.removeValue(5));                 // remove from empty list
    list.pushBack(2);
    list.pushFront(1);
    list.pushBack(3);
    CHECK(list.size() == 3 && list.getAt(0) == 1 && list.getAt(2) == 3);
    CHECK(list.removeValue(1));                  // head
    CHECK(list.removeValue(3));                  // tail
    list.pushBack(4);                            // tail pointer still correct?
    CHECK(list.size() == 2 && list.getAt(1) == 4);
    LinkedList<int> copy(list);                  // deep copy
    copy.pushBack(9);
    CHECK(list.size() == 2 && copy.size() == 3);
    for (int i = 0; i < 1000; i++) list.pushBack(i);
    CHECK(list.size() == 1002 && list.contains(999));
    bool threw = false;
    try { list.getAt(5000); } catch (const char*) { threw = true; }
    CHECK(threw);
}

static void t02_queue() {
    Queue<int> q;
    bool threw = false;
    try { q.dequeue(); } catch (const char*) { threw = true; }
    CHECK(threw);                                // dequeue on empty
    for (int i = 1; i <= 1000; i++) q.enqueue(i);
    CHECK(q.size() == 1000 && q.peek() == 1);
    CHECK(q.removeValue(500) && !q.contains(500));
    CHECK(q.positionOf(501) == 500);
    CHECK(q.removeValue(1000));                  // remove rear
    q.enqueue(2000);                             // rear pointer still valid
    int last = 0, n = 0;
    while (!q.isEmpty()) { last = q.dequeue(); n++; }
    CHECK(n == 999 && last == 2000);
}

static void t03_stack() {
    Stack<string> s;
    CHECK(s.isEmpty());
    bool threw = false;
    try { s.pop(); } catch (const char*) { threw = true; }
    CHECK(threw);
    s.push("a");
    s.push("b");
    s.push("c");
    CHECK(s.pop() == "c" && s.peek() == "b" && s.size() == 2);
    for (int i = 0; i < 1000; i++) s.push("x");
    CHECK(s.size() == 1002);
}

static void t04_inputValidation() {
    int v = 0;
    CHECK(!io::parseInt("abc", v));
    CHECK(!io::parseInt("", v));
    CHECK(!io::parseInt("   ", v));
    CHECK(!io::parseInt("12x", v));
    CHECK(!io::parseInt("99999999999", v));      // too long: would overflow
    CHECK(io::parseInt("  42 ", v) && v == 42);
    CHECK(io::parseInt("-7", v) && v == -7);
    CHECK(io::parseInt("\xEF\xBB\xBF" "5", v) && v == 5);   // UTF-8 BOM
    string parts[5];
    CHECK(io::splitLine("A|B||D", '|', parts, 5) == 4 && parts[1] == "B" && parts[2].empty());
    CHECK(io::toUpper("cs201") == "CS201");
}

static void t05_persistenceRoundTrip() {
    string folder = "src/tests/tmp";
    {
        RegistrationSystem sys;
        buildSmallCatalogue(sys);
        sys.addStudent(1, "Ali Khan", 18);
        sys.addStudent(2, "Sara Malik", 18);
        sys.addStudent(3, "Omar Shah", 18);
        sys.markCompleted(1, "CS101");
        sys.enroll(1, "CS201", 'A');
        sys.enroll(2, "CS101", 'A');
        sys.enroll(3, "CS101", 'A');
        sys.addStudent(4, "Hira Butt", 18);
        sys.enroll(4, "CS101", 'A');            // full -> waitlist
        CHECK(sys.saveToFolder(folder));
    }
    RegistrationSystem loaded;
    CHECK(loaded.loadFromFolder(folder));
    CHECK(loaded.courseCount() == 5 && loaded.prerequisiteCount() == 3 && loaded.studentCount() == 4);
    CHECK(loaded.findStudent(1)->hasCompleted("CS101") && loaded.findStudent(1)->isEnrolledIn("CS201"));
    Section* sec = loaded.findCourse("CS101")->getSection('A');
    CHECK(sec->roster.size() == 2 && sec->waitlist.size() == 1 && sec->waitlist.peek() == 4);
    CHECK(!loaded.loadFromFolder("folder/that/does/not/exist"));
}

// ================= Module 2 - Abdullah Ghaffar =================

static void t06_hashTable() {
    HashTable<string, int> table(5);
    for (int i = 0; i < 1000; i++) CHECK(table.insert("C" + std::to_string(i), i));
    CHECK(table.size() == 1000 && table.getCapacity() > 1000);   // resized many times
    CHECK(!table.insert("C10", 5));             // duplicate key rejected
    CHECK(*table.get("C777") == 777);
    CHECK(table.get("missing") == nullptr);
    CHECK(table.remove("C0") && !table.contains("C0") && !table.remove("C0"));
    CHECK(table.longestChain() <= 8);
    HashTable<int, int> ints;
    for (int i = 0; i < 1000; i++) ints.insert(2600000 + i, i);
    CHECK(*ints.get(2600999) == 999);
}

static void t07_topologicalSort() {
    CourseGraph g;
    const char* codes[6] = {"A", "B", "C", "D", "E", "F"};
    for (int i = 0; i < 6; i++) g.addCourse(codes[i]);
    CHECK(g.addCourse("A") == -1);              // duplicate
    g.addPrerequisite("A", "C");
    g.addPrerequisite("B", "C");
    g.addPrerequisite("C", "D");
    g.addPrerequisite("D", "F");
    g.addPrerequisite("E", "F");
    CHECK(!g.addPrerequisite("A", "C"));        // duplicate edge
    CHECK(!g.addPrerequisite("A", "A"));        // self loop
    CHECK(!g.addPrerequisite("A", "Z"));        // missing course
    string order[6];
    CHECK(g.topologicalSort(order));
    int pos[6];
    for (int i = 0; i < 6; i++) pos[g.indexOf(order[i])] = i;
    // Every edge u -> v must have u before v.
    CHECK(pos[0] < pos[2] && pos[1] < pos[2] && pos[2] < pos[3] && pos[3] < pos[5] && pos[4] < pos[5]);
    for (int i = 0; i < 1000; i++) g.addCourse("X" + std::to_string(i));   // grows arrays
    CHECK(g.size() == 1006 && g.hasPrerequisite("C", "D"));
}

static void t08_cycleDetection() {
    CourseGraph g;
    g.addCourse("CS101");
    g.addCourse("CS201");
    g.addCourse("CS301");
    g.addCourse("CS401");
    g.addPrerequisite("CS101", "CS201");
    g.addPrerequisite("CS201", "CS301");
    g.addPrerequisite("CS301", "CS401");
    LinkedList<string> path;
    CHECK(!g.detectCycle(path) && path.isEmpty());
    g.addPrerequisite("CS401", "CS201");        // CS201 -> CS301 -> CS401 -> CS201
    CHECK(g.detectCycle(path));
    CHECK(path.size() == 4 && path.getAt(0) == "CS201" && path.getAt(1) == "CS301" &&
          path.getAt(2) == "CS401" && path.getAt(3) == "CS201");
    string order[4];
    CHECK(!g.topologicalSort(order));           // no valid order with a cycle
    bool done[4] = {false, false, false, false};
    int credits[4] = {3, 3, 3, 3}, sem[4];
    CHECK(g.semesterPlan(done, credits, 18, sem) == -1);
    CHECK(g.removePrerequisite("CS401", "CS201"));
    CHECK(!g.detectCycle(path));
}

static void t09_semesterPlan() {
    CourseGraph g;
    for (int i = 0; i < 6; i++) g.addCourse(string(1, (char)('A' + i)));
    g.addPrerequisite("A", "B");
    g.addPrerequisite("B", "C");
    g.addPrerequisite("A", "D");
    bool done[6] = {false, false, false, false, false, false};
    int credits[6] = {3, 3, 3, 3, 3, 3};
    int sem[6];
    int n = g.semesterPlan(done, credits, 6, sem);   // at most 2 courses per semester
    CHECK(n >= 3);
    CHECK(sem[0] < sem[1] && sem[1] < sem[2] && sem[0] < sem[3]);   // prerequisites first
    for (int s = 1; s <= n; s++) {
        int load = 0;
        for (int v = 0; v < 6; v++)
            if (sem[v] == s) load += credits[v];
        CHECK(load <= 6);
    }
    done[0] = true;                                  // student already passed A
    n = g.semesterPlan(done, credits, 18, sem);
    CHECK(sem[0] == 0 && sem[1] == 1 && sem[3] == 1 && sem[2] == 2 && n == 2);
}

static void t10_timeClash() {
    Section a, b, c, d;
    a.set('A', 10, 0, 2, 9, 2);      // Mon/Wed 09-11
    b.set('B', 10, 2, -1, 10, 1);    // Wed 10-11      -> overlaps on Wed
    c.set('C', 10, 0, -1, 11, 2);    // Mon 11-13      -> touches at 11:00, no clash
    d.set('D', 10, 1, 3, 9, 2);      // Tue/Thu        -> different days
    CHECK(a.clashesWith(b) && b.clashesWith(a));
    CHECK(!a.clashesWith(c) && !a.clashesWith(d));
    CHECK(validSectionTime(0, 2, 8, 2) && !validSectionTime(0, 0, 8, 2) && !validSectionTime(0, -1, 17, 2));
    CHECK(a.timeString() == "Mon/Wed 09:00-11:00");
}

// ================= Module 3 - Zain Abdullah =================

static void t11_avlTree() {
    AVLTree<int> tree;
    CHECK(!tree.remove(5));                      // remove from empty tree
    for (int i = 1; i <= 1000; i++) tree.insert(i, i * 10);   // sorted input: worst case for a plain BST
    CHECK(tree.size() == 1000 && tree.isValid());
    CHECK(tree.getHeight() <= 1.44 * std::log2(1001.0) + 1);  // AVL height bound
    CHECK(!tree.insert(500, 0));                 // duplicate key
    CHECK(*tree.search(777) == 7770 && tree.search(5000) == nullptr);
    int root = tree.rootKey();
    CHECK(tree.remove(root) && !tree.contains(root) && tree.isValid());   // delete the root
    int prev = -1, ordered = 1;
    tree.inorder([&](int key, int&) { if (key <= prev) ordered = 0; prev = key; });
    CHECK(ordered == 1);
    for (int i = 1; i <= 1000; i++) tree.remove(i);
    CHECK(tree.isEmpty() && tree.getHeight() == 0);
    tree.insert(42, 1);                          // single node
    CHECK(tree.remove(42) && tree.isEmpty());
}

static void t12_prerequisiteRule() {
    RegistrationSystem sys;
    buildSmallCatalogue(sys);
    sys.addStudent(100, "Ali", 18);
    CHECK(sys.enroll(100, "CS201", 'A') == EnrollStatus::MISSING_PREREQ);
    CHECK(sys.markCompleted(100, "CS101"));
    CHECK(sys.enroll(100, "CS201", 'A') == EnrollStatus::ENROLLED);
    CHECK(sys.enroll(100, "CS201", 'A') == EnrollStatus::ALREADY_ENROLLED);
    CHECK(sys.enroll(100, "CS101", 'A') == EnrollStatus::ALREADY_COMPLETED);
    CHECK(sys.enroll(999, "CS101", 'A') == EnrollStatus::NO_STUDENT);
    CHECK(sys.enroll(100, "XX999", 'A') == EnrollStatus::NO_COURSE);
    CHECK(sys.enroll(100, "HU101", 'C') == EnrollStatus::NO_SECTION);
}

static void t13_creditLimit() {
    RegistrationSystem sys;
    buildSmallCatalogue(sys);
    CHECK(!sys.addStudent(1, "Low", 2));         // below minimum limit
    sys.addStudent(1, "Low Limit", 5);
    CHECK(sys.enroll(1, "CS101", 'A') == EnrollStatus::ENROLLED);    // 3 credits
    CHECK(sys.enroll(1, "MT101", 'B') == EnrollStatus::CREDIT_LIMIT); // 3 + 3 > 5
    CHECK(sys.enroll(1, "HU101", 'A') == EnrollStatus::ENROLLED);    // 3 + 2 = 5
    CHECK(sys.findStudent(1)->currentCredits == 5);
    CHECK(sys.drop(1, "CS101") && sys.findStudent(1)->currentCredits == 2);
}

static void t14_clashRule() {
    RegistrationSystem sys;
    buildSmallCatalogue(sys);
    sys.addStudent(1, "Clash Test", 18);
    CHECK(sys.enroll(1, "CS101", 'A') == EnrollStatus::ENROLLED);    // Mon/Wed 08-10
    CHECK(sys.enroll(1, "MT101", 'A') == EnrollStatus::TIME_CLASH);  // Mon 09-11
    CHECK(sys.lastMessage().find("CS101") != string::npos);
    CHECK(sys.enroll(1, "MT101", 'B') == EnrollStatus::ENROLLED);    // Tue 14-16
}

static void t15_waitlistPromotion() {
    RegistrationSystem sys;
    buildSmallCatalogue(sys);                    // CS101 A has 2 seats
    for (int id = 1; id <= 5; id++) sys.addStudent(id, "Student " + std::to_string(id), 18);
    CHECK(sys.enroll(1, "CS101", 'A') == EnrollStatus::ENROLLED);
    CHECK(sys.enroll(2, "CS101", 'A') == EnrollStatus::ENROLLED);
    CHECK(sys.enroll(3, "CS101", 'A') == EnrollStatus::WAITLISTED);
    CHECK(sys.enroll(4, "CS101", 'A') == EnrollStatus::WAITLISTED);
    CHECK(sys.enroll(5, "CS101", 'A') == EnrollStatus::WAITLISTED);
    CHECK(sys.enroll(3, "CS101", 'A') == EnrollStatus::ALREADY_WAITLISTED);
    // Student 3 becomes ineligible (clash) - must be skipped on promotion.
    CHECK(sys.enroll(3, "MT101", 'A') == EnrollStatus::ENROLLED);
    CHECK(sys.drop(1, "CS101"));
    Section* sec = sys.findCourse("CS101")->getSection('A');
    CHECK(sys.findStudent(4)->isEnrolledIn("CS101"));         // next eligible in FIFO order
    CHECK(!sys.findStudent(3)->isEnrolledIn("CS101"));
    CHECK(sec->roster.size() == 2 && sec->waitlist.size() == 1 && sec->waitlist.peek() == 5);
    CHECK(sys.leaveWaitlist(5, "CS101", 'A') && sec->waitlist.isEmpty());
}

static void t16_removeStudent() {
    RegistrationSystem sys;
    buildSmallCatalogue(sys);
    sys.addStudent(10, "A", 18);
    sys.addStudent(20, "B", 18);
    sys.addStudent(30, "C", 18);
    CHECK(!sys.addStudent(10, "Duplicate", 18));            // duplicate ID
    sys.enroll(10, "CS101", 'A');
    sys.enroll(20, "CS101", 'A');
    sys.enroll(30, "CS101", 'A');                           // waitlisted
    CHECK(sys.removeStudent(10));
    CHECK(sys.findStudent(10) == nullptr && sys.studentCount() == 2);
    CHECK(sys.findStudent(30)->isEnrolledIn("CS101"));     // got the freed seat
    CHECK(!sys.removeStudent(10));                          // missing record
}

static void t17_fullDatasetMemory() {
    RegistrationSystem sys;
    bool ok = sys.loadFromFolder("data");
    CHECK(ok);
    if (!ok) return;
    CHECK(sys.studentCount() >= 1000);
    CHECK(sys.studentTreeHeight() <= 1.44 * std::log2(sys.studentCount() + 1.0) + 1);
    LinkedList<string> cycle;
    CHECK(!sys.findCycle(cycle));
    sys.clearAll();                               // free everything, then reload
    CHECK(sys.loadFromFolder("data") && sys.studentCount() >= 1000);
}   // destructor runs here; runTest checks that every allocation was freed

int main() {
    cout << "Running test cases...\n\n";
    runTest("T01", "LinkedList: insert/remove head, tail, empty, copy", t01_linkedList);
    runTest("T02", "Queue: FIFO order, remove from middle, empty", t02_queue);
    runTest("T03", "Stack: LIFO order, pop on empty", t03_stack);
    runTest("T04", "Input validation: letters, empty, overflow", t04_inputValidation);
    runTest("T05", "Save and load round trip, missing folder", t05_persistenceRoundTrip);
    runTest("T06", "HashTable: 1000 keys, resize, duplicates", t06_hashTable);
    runTest("T07", "Topological sort respects every edge", t07_topologicalSort);
    runTest("T08", "Circular prerequisite reported exactly", t08_cycleDetection);
    runTest("T09", "Semester plan: order and credit cap", t09_semesterPlan);
    runTest("T10", "Timetable clash detection", t10_timeClash);
    runTest("T11", "AVL: 1000 sorted keys, root delete, empty", t11_avlTree);
    runTest("T12", "Enrolment: prerequisite and lookup errors", t12_prerequisiteRule);
    runTest("T13", "Enrolment: credit-hour limit", t13_creditLimit);
    runTest("T14", "Enrolment: timetable clash rejected", t14_clashRule);
    runTest("T15", "Waitlist: FIFO auto-promotion on drop", t15_waitlistPromotion);
    runTest("T16", "Remove student frees seat, duplicate ID", t16_removeStudent);
    runTest("T17", "Full 1000+ record dataset, no leaks", t17_fullDatasetMemory);
    cout << "\n" << passed << " passed, " << failed << " failed.\n";
    return failed == 0 ? 0 : 1;
}
