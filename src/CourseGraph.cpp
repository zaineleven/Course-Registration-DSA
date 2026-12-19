// CourseGraph.cpp
// Module 2 (Course catalogue and graph) - Owner: Abdullah Ghaffar
#include "CourseGraph.h"
#include "Queue.h"
#include "Stack.h"

CourseGraph::CourseGraph(int initialCapacity)
    : vertexCount(0), capacity(initialCapacity < 1 ? 16 : initialCapacity), edgeCount(0), index(31) {
    adj = new LinkedList<int>[capacity];
    radj = new LinkedList<int>[capacity];
    codes = new std::string[capacity];
}

CourseGraph::~CourseGraph() {
    delete[] adj;
    delete[] radj;
    delete[] codes;
}

// Doubles the vertex arrays. O(V + E), amortised O(1) per added course.
void CourseGraph::grow() {
    int newCapacity = capacity * 2;
    LinkedList<int>* newAdj = new LinkedList<int>[newCapacity];
    LinkedList<int>* newRadj = new LinkedList<int>[newCapacity];
    std::string* newCodes = new std::string[newCapacity];
    for (int i = 0; i < vertexCount; i++) {
        newAdj[i] = adj[i];      // deep copy (LinkedList::operator=)
        newRadj[i] = radj[i];
        newCodes[i] = codes[i];
    }
    delete[] adj;
    delete[] radj;
    delete[] codes;
    adj = newAdj;
    radj = newRadj;
    codes = newCodes;
    capacity = newCapacity;
}

int CourseGraph::addCourse(const std::string& code) {
    if (code.empty() || index.contains(code)) return -1;
    if (vertexCount == capacity) grow();
    int v = vertexCount++;
    codes[v] = code;
    index.insert(code, v);
    return v;
}

int CourseGraph::indexOf(const std::string& code) const {
    int* v = index.get(code);
    return v == nullptr ? -1 : *v;
}

const std::string& CourseGraph::codeAt(int v) const {
    if (v < 0 || v >= vertexCount) throw "CourseGraph::codeAt bad vertex";
    return codes[v];
}

bool CourseGraph::addPrerequisite(const std::string& pre, const std::string& course) {
    int u = indexOf(pre), v = indexOf(course);
    if (u < 0 || v < 0 || u == v) return false;
    if (adj[u].contains(v)) return false;   // already a prerequisite
    adj[u].pushBack(v);
    radj[v].pushBack(u);
    edgeCount++;
    return true;
}

bool CourseGraph::removePrerequisite(const std::string& pre, const std::string& course) {
    int u = indexOf(pre), v = indexOf(course);
    if (u < 0 || v < 0) return false;
    if (!adj[u].removeValue(v)) return false;
    radj[v].removeValue(u);
    edgeCount--;
    return true;
}

bool CourseGraph::hasPrerequisite(const std::string& pre, const std::string& course) const {
    int u = indexOf(pre), v = indexOf(course);
    if (u < 0 || v < 0) return false;
    return adj[u].contains(v);
}

void CourseGraph::getPrerequisites(const std::string& code, LinkedList<std::string>& out) const {
    out.clear();
    int v = indexOf(code);
    if (v < 0) return;
    for (Node<int>* p = radj[v].begin(); p != nullptr; p = p->next) out.pushBack(codes[p->data]);
}

void CourseGraph::getDependents(const std::string& code, LinkedList<std::string>& out) const {
    out.clear();
    int v = indexOf(code);
    if (v < 0) return;
    for (Node<int>* p = adj[v].begin(); p != nullptr; p = p->next) out.pushBack(codes[p->data]);
}

int CourseGraph::inDegree(int v) const {
    if (v < 0 || v >= vertexCount) return -1;
    return radj[v].size();
}

// Kahn's algorithm: repeatedly take a course with no remaining prerequisites.
// O(V + E) time, O(V) extra space.
bool CourseGraph::topologicalSort(std::string* order) const {
    if (vertexCount == 0) return true;
    int* indeg = new int[vertexCount];
    Queue<int> ready;
    for (int v = 0; v < vertexCount; v++) {
        indeg[v] = radj[v].size();
        if (indeg[v] == 0) ready.enqueue(v);
    }
    int taken = 0;
    while (!ready.isEmpty()) {
        int u = ready.dequeue();
        order[taken++] = codes[u];
        for (Node<int>* p = adj[u].begin(); p != nullptr; p = p->next)
            if (--indeg[p->data] == 0) ready.enqueue(p->data);
    }
    delete[] indeg;
    return taken == vertexCount;
}

// Level-by-level Kahn's algorithm. A course unlocked in semester s can only
// be taken from semester s+1, and each semester holds at most maxCredits.
// O(S * V + E) where S is the number of semesters produced.
int CourseGraph::semesterPlan(const bool* done, const int* credits, int maxCredits, int* semesterOf) const {
    if (vertexCount == 0) return 0;
    int* indeg = new int[vertexCount];
    int remaining = 0;
    for (int v = 0; v < vertexCount; v++) {
        semesterOf[v] = done[v] ? 0 : -1;
        indeg[v] = 0;
        if (done[v]) continue;
        remaining++;
        for (Node<int>* p = radj[v].begin(); p != nullptr; p = p->next)
            if (!done[p->data]) indeg[v]++;
    }

    Queue<int> available;
    for (int v = 0; v < vertexCount; v++)
        if (!done[v] && indeg[v] == 0) available.enqueue(v);

    int semester = 0;
    while (!available.isEmpty()) {
        semester++;
        int load = 0;
        bool tookAny = false;
        Queue<int> carry;      // eligible but did not fit this semester
        Queue<int> unlocked;   // become eligible from next semester
        int n = available.size();
        for (int i = 0; i < n; i++) {
            int v = available.dequeue();
            // A single course bigger than the cap is still allowed alone,
            // otherwise the plan could never finish.
            if (load + credits[v] <= maxCredits || !tookAny) {
                semesterOf[v] = semester;
                load += credits[v];
                tookAny = true;
                remaining--;
                for (Node<int>* p = adj[v].begin(); p != nullptr; p = p->next) {
                    int w = p->data;
                    if (!done[w] && --indeg[w] == 0) unlocked.enqueue(w);
                }
            } else {
                carry.enqueue(v);
            }
        }
        while (!carry.isEmpty()) available.enqueue(carry.dequeue());
        while (!unlocked.isEmpty()) available.enqueue(unlocked.dequeue());
    }
    delete[] indeg;
    return remaining == 0 ? semester : -1;
}

// Iterative DFS. colour: 0 = not visited, 1 = on the current DFS path,
// 2 = finished. An edge to a colour-1 vertex closes a cycle; the cycle is
// rebuilt by walking parent[] back and reversing it with a stack.
// O(V + E) time, O(V) extra space.
bool CourseGraph::detectCycle(LinkedList<std::string>& path) const {
    path.clear();
    if (vertexCount == 0) return false;
    int* colour = new int[vertexCount];
    int* parent = new int[vertexCount];
    Node<int>** nextEdge = new Node<int>*[vertexCount];   // per-vertex edge cursor
    for (int v = 0; v < vertexCount; v++) {
        colour[v] = 0;
        parent[v] = -1;
        nextEdge[v] = nullptr;
    }

    bool found = false;
    Stack<int> dfs;
    for (int start = 0; start < vertexCount && !found; start++) {
        if (colour[start] != 0) continue;
        colour[start] = 1;
        nextEdge[start] = adj[start].begin();
        dfs.push(start);

        while (!dfs.isEmpty() && !found) {
            int u = dfs.peek();
            if (nextEdge[u] == nullptr) {       // all edges of u explored
                colour[u] = 2;
                dfs.pop();
                continue;
            }
            int w = nextEdge[u]->data;
            nextEdge[u] = nextEdge[u]->next;
            if (colour[w] == 0) {
                colour[w] = 1;
                parent[w] = u;
                nextEdge[w] = adj[w].begin();
                dfs.push(w);
            } else if (colour[w] == 1) {        // back edge u -> w
                Stack<int> reversed;
                for (int x = u; x != w; x = parent[x]) reversed.push(x);
                reversed.push(w);
                while (!reversed.isEmpty()) path.pushBack(codes[reversed.pop()]);
                path.pushBack(codes[w]);        // close the loop
                found = true;
            }
        }
    }

    delete[] colour;
    delete[] parent;
    delete[] nextEdge;
    return found;
}

void CourseGraph::clear() {
    for (int v = 0; v < vertexCount; v++) {
        adj[v].clear();
        radj[v].clear();
        codes[v].clear();
    }
    index.clear();
    vertexCount = 0;
    edgeCount = 0;
}
