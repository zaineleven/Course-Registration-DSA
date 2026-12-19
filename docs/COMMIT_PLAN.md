# G08 / P6 – Module split and commit plan

Handout rules this plan satisfies: at least 15 meaningful commits in total, and at least 4 per member.
This plan has **21 commits: Mahad 8, Abdullah 6, Zain 7.**

## Modules

| Module | Owner | Files | Lines |
|---|---|---|---|
| 1. Linear structures, menu, validation, persistence, dataset | **Mahad Munir** (leader) | `include/Node.h`, `include/LinkedList.h`, `include/Queue.h`, `include/Stack.h`, `include/InputUtils.h`, `src/InputUtils.cpp`, `src/Persistence.cpp`, `src/main.cpp`, `data/generator.cpp`, `README.txt`, `build.bat`, `.gitignore`, tests T01–T05 | ~1,070 |
| 2. Hash table, course graph, sections, study plans, cycle detection | **Abdullah Ghaffar** | `include/HashTable.h`, `include/CourseGraph.h`, `src/CourseGraph.cpp`, `include/Course.h`, `src/Course.cpp`, `src/CatalogManager.cpp`, tests T06–T10 | ~1,000 |
| 3. AVL tree, students, enrolment rules, waitlists, reports, test framework | **Zain Abdullah** | `include/AVLTree.h`, `include/Student.h`, `src/Student.cpp`, `include/RegistrationSystem.h`, `src/RegistrationSystem.cpp`, test framework + T11–T17 | ~1,000 |

Every file has an `Owner:` line at the top, which matches the contribution table in the report.

## One-time setup

1. **Mahad** creates a **private** GitHub repo (e.g. `DSL_G08_P6`) and adds Abdullah, Zain and the instructor as collaborators.
2. Each member clones it into a new folder. Do not put it inside a folder that is already a git repo.
   On Abdullah's PC, `C:\Users\Administrator` is itself a git repo, so use a fresh clone and not this working folder.
   ```
   git clone https://github.com/<mahad>/DSL_G08_P6.git
   cd DSL_G08_P6
   git config user.name  "<your name>"
   git config user.email "<email linked to YOUR GitHub account>"
   ```
3. Everyone gets a copy of the finished `P6_CourseRegistration` folder to copy their own files from.
4. Before every commit, run `git pull`. After it, run `git push`. Do the steps **in the order below**, so nobody edits the same file at the same time.

To make a commit, copy in only the file(s) listed, then:
```
git add <files>
git commit -m "<message>"
git push
```

## Commit order

| # | Who | Files to add | Commit message |
|---|---|---|---|
| 1 | Mahad | `README.txt`, `.gitignore`, `src/tests/tmp/.gitkeep` | Set up project structure, README and .gitignore |
| 2 | Mahad | `include/Node.h`, `include/LinkedList.h` | Add generic Node and singly linked list with head/tail |
| 3 | Mahad | `include/Queue.h`, `include/Stack.h` | Add linked Queue (FIFO) and Stack (LIFO) |
| 4 | Abdullah | `include/HashTable.h` | Add hash table with separate chaining and automatic resize |
| 5 | Zain | `include/AVLTree.h` | Add AVL tree with LL/LR/RR/RL rotations, insert, remove, search |
| 6 | Abdullah | `include/Course.h`, `src/Course.cpp` | Add Course and Section with timetable clash check |
| 7 | Zain | `include/Student.h`, `src/Student.cpp` | Add Student record and Enrollment |
| 8 | Abdullah | `include/CourseGraph.h`, `src/CourseGraph.cpp` (**without** `detectCycle` – leave its body as `return false;`) | Add directed course graph with Kahn topological sort and semester plan |
| 9 | Abdullah | `src/CourseGraph.cpp` (full version with `detectCycle`) | Detect circular prerequisites with iterative DFS and report the cycle |
| 10 | Zain | `include/RegistrationSystem.h` | Add RegistrationSystem interface connecting all structures |
| 11 | Mahad | `include/InputUtils.h`, `src/InputUtils.cpp` | Add safe input parsing and validation helpers |
| 12 | Abdullah | `src/CatalogManager.cpp` (full) | Implement catalogue operations, topological order and study plans |
| 13 | Zain | `src/RegistrationSystem.cpp`: only `statusText`, constructor, destructor, `clearAll`, `addStudent`, `findStudent`, `removeStudent`, `showStudent`, `listStudents`, `markCompleted` | Implement student records stored in the AVL tree |
| 14 | Zain | `src/RegistrationSystem.cpp`: add `checkEligibility`, `placeInSection`, `enroll`, `promoteFromWaitlist`, `drop`, `leaveWaitlist`, `removeFromAllWaitlists` | Enforce prerequisites, credit limit and clashes; add waitlist auto-promotion |
| 15 | Mahad | `src/Persistence.cpp` | Save and load courses, students, registrations and waitlists |
| 16 | Mahad | `src/main.cpp`, `build.bat` | Add menu-driven console interface |
| 17 | Mahad | `data/generator.cpp`, `data/courses.txt`, `data/students.txt` | Add dataset generator and 1200-student dataset |
| 18 | Zain | `src/RegistrationSystem.cpp` (full: adds `showRoster`, `showTimetable`, `printStatistics`) | Add roster, timetable and statistics reports |
| 19 | Zain | `src/tests/test_runner.cpp`: framework + allocation counter + `buildSmallCatalogue` + T11–T17 (main() calls only these) | Add test runner with leak counter and registration tests |
| 20 | Mahad | `src/tests/test_runner.cpp`: add T01–T05 + their `runTest` lines | Add tests for linear structures, validation and persistence |
| 21 | Abdullah | `src/tests/test_runner.cpp`: add T06–T10 + their `runTest` lines | Add tests for hash table, graph, plans and clashes |

The program fully compiles and runs from commit 18 onward. Commits 13, 14 and 18 add `RegistrationSystem.cpp` one group of functions at a time: paste in only the functions listed for that step.

## Before submitting

- `build.bat`, then `generator`, `run_tests` (all 17 must pass), then `registration`.
- Take screenshots of every menu option for `docs/screenshots/`.
- Put the repo link and the demo video link in `README.txt` (one more commit by Mahad is fine).
- Viva: each member must be able to explain and change **their own files** without help. For example:
  - Zain: AVL rotations, a 5-key insert trace, turning the min-ID search into a max.
  - Abdullah: Kahn's algorithm, DFS colours and the cycle path, hash resize.
  - Mahad: queue/list pointer updates, the input parser, the file format.
