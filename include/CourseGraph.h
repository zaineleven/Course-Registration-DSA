// CourseGraph.h
// Module 2 (Course catalogue and graph) - Owner: Abdullah Ghaffar
// Directed graph of courses. An edge  pre -> course  means "pre is a
// prerequisite of course". Vertices are numbered 0..V-1; the hash table
// "index" maps a course code to its vertex number in O(1).
//
// Two adjacency lists are kept:
//   adj[v]  = courses that need v        (out-edges, used by sorts and DFS)
//   radj[v] = prerequisites of course v  (in-edges, used when enrolling)
// so both "what does X unlock" and "what does X need" are O(degree).
#ifndef COURSEGRAPH_H
#define COURSEGRAPH_H

#include <string>
#include "LinkedList.h"
#include "HashTable.h"

class CourseGraph {
private:
    LinkedList<int>* adj;
    LinkedList<int>* radj;
    std::string* codes;          // vertex id -> course code
    int vertexCount;
    int capacity;
    int edgeCount;
    HashTable<std::string, int> index;   // course code -> vertex id

    void grow();

public:
    explicit CourseGraph(int initialCapacity = 16);
    CourseGraph(const CourseGraph&) = delete;
    CourseGraph& operator=(const CourseGraph&) = delete;
    ~CourseGraph();

    int addCourse(const std::string& code);              // vertex id, or -1 if duplicate
    int indexOf(const std::string& code) const;          // -1 if missing
    const std::string& codeAt(int v) const;

    bool addPrerequisite(const std::string& pre, const std::string& course);
    bool removePrerequisite(const std::string& pre, const std::string& course);
    bool hasPrerequisite(const std::string& pre, const std::string& course) const;

    void getPrerequisites(const std::string& code, LinkedList<std::string>& out) const;
    void getDependents(const std::string& code, LinkedList<std::string>& out) const;
    int inDegree(int v) const;

    int size() const { return vertexCount; }
    int edges() const { return edgeCount; }

    // Kahn's algorithm. Fills order[0..V-1]; false if there is a cycle.
    bool topologicalSort(std::string* order) const;

    // Semester-wise plan (Kahn's algorithm level by level, with a credit cap
    // per semester). done[v] = course already completed/in progress.
    // Fills semesterOf[v] (0 for done courses). Returns the number of
    // semesters, or -1 if a cycle blocks some courses.
    int semesterPlan(const bool* done, const int* credits, int maxCredits, int* semesterOf) const;

    // Iterative DFS with an explicit stack (white/grey/black colouring).
    // On a cycle, path receives e.g. CS201, CS301, CS401, CS201.
    bool detectCycle(LinkedList<std::string>& path) const;

    void clear();
};

#endif
