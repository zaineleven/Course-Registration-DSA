// generator.cpp
// Module 1 (Menu, validation, persistence) - Owner: Mahad Munir
// Dataset generator: writes courses.txt and students.txt in the format read
// by RegistrationSystem::loadFromFolder.
//
//   g++ -std=c++17 data/generator.cpp -o generator
//   generator [studentCount] [seed] [outputFolder]       (defaults: 1200 20261016 data)
//
// The course graph it creates is always acyclic: a course only gets
// prerequisites from the one or two levels just below it. Students only
// complete a course after completing its prerequisites, so the data is
// realistic. Some ENROLL lines are meant to fail (clash, credit limit) or to
// land on a waitlist; the loader checks every rule while reading them.
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

using std::string;

const int LEVELS = 8;              // one level per semester
const int PER_LEVEL = 8;           // courses per level
const int COURSES = LEVELS * PER_LEVEL;
const int MAX_PRE = 3;

const char* PREFIX[PER_LEVEL] = {"CS", "CS", "CS", "SE", "MT", "MT", "HU", "EE"};
const char* SUBJECT[PER_LEVEL] = {"Programming", "Data Structures", "Algorithms", "Software Design",
                                  "Calculus", "Statistics", "Communication", "Digital Logic"};
const char* STAGE[LEVELS] = {"Introduction to", "Fundamentals of", "Applied", "Intermediate",
                             "Advanced", "Topics in", "Systems for", "Research in"};
const char* FIRST[20] = {"Ali", "Ahmed", "Sara", "Ayesha", "Hamza", "Fatima", "Usman", "Zainab", "Bilal", "Hira",
                         "Omar", "Maryam", "Hassan", "Iqra", "Saad", "Noor", "Taha", "Amna", "Fahad", "Mahnoor"};
const char* LAST[20] = {"Khan", "Ahmed", "Malik", "Butt", "Raza", "Sheikh", "Qureshi", "Chaudhry", "Abbasi", "Mirza",
                        "Hussain", "Iqbal", "Siddiqui", "Javed", "Farooq", "Aslam", "Nawaz", "Shah", "Rana", "Tariq"};

int randomBetween(int lo, int hi) { return lo + std::rand() % (hi - lo + 1); }

int main(int argc, char* argv[]) {
    int studentCount = argc > 1 ? std::atoi(argv[1]) : 1200;
    unsigned int seed = argc > 2 ? (unsigned int)std::atoi(argv[2]) : 20261016u;
    string folder = argc > 3 ? argv[3] : "data";
    if (studentCount < 1) studentCount = 1200;
    std::srand(seed);

    string code[COURSES];
    int credits[COURSES];
    int preCount[COURSES];
    int sectionsOf[COURSES];
    int pre[COURSES][MAX_PRE];

    std::ofstream courses(folder + "/courses.txt");
    std::ofstream students(folder + "/students.txt");
    if (!courses || !students) {
        std::cout << "Cannot write to folder '" << folder << "'. Run from the project root.\n";
        return 1;
    }

    // ---- courses and sections ----
    courses << "# Generated dataset (seed " << seed << ")\n";
    int sectionTotal = 0;
    for (int level = 0; level < LEVELS; level++) {
        for (int j = 0; j < PER_LEVEL; j++) {
            int v = level * PER_LEVEL + j;
            int number = (level / 2 + 1) * 100 + (level % 2) * 50 + j + 1;
            code[v] = string(PREFIX[j]) + std::to_string(number);
            int creditChoices[6] = {3, 3, 3, 3, 4, 1};
            credits[v] = (j == 6) ? 2 : creditChoices[randomBetween(0, 5)];
            courses << "COURSE|" << code[v] << "|" << STAGE[level] << " " << SUBJECT[j] << "|" << credits[v] << "\n";

            int sections = randomBetween(1, 3);
            sectionsOf[v] = sections;
            for (int s = 0; s < sections; s++) {
                int day1 = randomBetween(0, 4);
                int day2 = randomBetween(0, 1) ? -1 : (day1 + 2) % 5;
                int duration = randomBetween(1, 2);
                int start = randomBetween(8, 17 - duration);
                courses << "SECTION|" << code[v] << "|" << (char)('A' + s) << "|" << randomBetween(30, 60) << "|"
                        << day1 << "|" << day2 << "|" << start << "|" << duration << "\n";
                sectionTotal++;
            }
        }
    }

    // ---- prerequisites: only from the 1-2 levels below, so no cycles ----
    int edgeTotal = 0;
    for (int v = 0; v < COURSES; v++) {
        preCount[v] = 0;
        int level = v / PER_LEVEL;
        if (level == 0) continue;
        int want = randomBetween(1, 2);
        if (randomBetween(1, 100) <= 75) {               // same subject, previous level
            pre[v][preCount[v]++] = v - PER_LEVEL;
            want--;
        }
        for (int tries = 0; tries < 10 && want > 0 && preCount[v] < MAX_PRE; tries++) {
            int fromLevel = level - randomBetween(1, level >= 2 ? 2 : 1);
            int u = fromLevel * PER_LEVEL + randomBetween(0, PER_LEVEL - 1);
            bool dup = false;
            for (int k = 0; k < preCount[v]; k++)
                if (pre[v][k] == u) dup = true;
            if (dup) continue;
            pre[v][preCount[v]++] = u;
            want--;
        }
        for (int k = 0; k < preCount[v]; k++) {
            courses << "PREREQ|" << code[pre[v][k]] << "|" << code[v] << "\n";
            edgeTotal++;
        }
    }

    // ---- students ----
    students << "# Generated dataset (seed " << seed << ")\n";
    bool* done = new bool[COURSES];
    int enrollLines = 0;
    // ENROLL lines are written after all STUDENT lines, so keep them in memory.
    string* enrollBuffer = new string[studentCount];
    for (int i = 0; i < studentCount; i++) {
        int id = 2600001 + i;
        int progress = randomBetween(0, LEVELS - 1);   // levels already studied
        int limits[5] = {18, 18, 18, 15, 21};
        for (int v = 0; v < COURSES; v++) done[v] = false;

        students << "STUDENT|" << id << "|" << FIRST[randomBetween(0, 19)] << " " << LAST[randomBetween(0, 19)]
                 << "|" << limits[randomBetween(0, 4)] << "|";
        bool first = true;
        for (int v = 0; v < progress * PER_LEVEL; v++) {
            bool ready = true;
            for (int k = 0; k < preCount[v]; k++)
                if (!done[pre[v][k]]) ready = false;
            if (ready && randomBetween(1, 100) <= 85) {
                done[v] = true;
                students << (first ? "" : ",") << code[v];
                first = false;
            }
        }
        students << "\n";

        // Try to register in up to 5 courses whose prerequisites are complete.
        int wanted = randomBetween(3, 5);
        for (int tries = 0; tries < 15 && wanted > 0; tries++) {
            int level = progress + randomBetween(0, 1);
            if (level >= LEVELS) level = LEVELS - 1;
            int v = level * PER_LEVEL + randomBetween(0, PER_LEVEL - 1);
            if (done[v]) continue;
            bool ready = true;
            for (int k = 0; k < preCount[v]; k++)
                if (!done[pre[v][k]]) ready = false;
            if (!ready) continue;
            enrollBuffer[i] += "ENROLL|" + std::to_string(id) + "|" + code[v] + "|" + (char)('A' + randomBetween(0, sectionsOf[v] - 1)) + "\n";
            enrollLines++;
            wanted--;
        }
    }
    for (int i = 0; i < studentCount; i++) students << enrollBuffer[i];

    delete[] done;
    delete[] enrollBuffer;

    std::cout << "Generated " << COURSES << " courses, " << sectionTotal << " sections, " << edgeTotal
              << " prerequisites, " << studentCount << " students and " << enrollLines
              << " registration requests in '" << folder << "'.\n";
    std::cout << "Total records: " << COURSES + sectionTotal + edgeTotal + studentCount + enrollLines << "\n";
    return 0;
}
