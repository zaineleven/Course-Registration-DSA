\# Course Registration and Prerequisite Planner



A C++17 Data Structures Lab semester project developed by Group G08 (P6) at Air University.



\## Overview



The Course Registration and Prerequisite Planner is a console-based application designed to manage university courses, students, prerequisites and course registrations.



It uses different data structures to organize records, validate registration requests, manage waiting lists and analyze course prerequisites.



\## Objectives



\- Manage student and course records.

\- Maintain course prerequisite relationships.

\- Validate student registration requests.

\- Enforce credit-hour and timetable restrictions.

\- Manage waiting lists and promote eligible students when seats become available.

\- Analyze prerequisite relationships and detect circular dependencies.

\- Save and load project data.



\## Technologies



\- \*\*Language:\*\* C++

\- \*\*Standard:\*\* C++17

\- \*\*Compiler:\*\* GCC (g++)

\- \*\*Platform:\*\* Windows

\- \*\*Interface:\*\* Console-based application



\## Data Structures Used



| Data Structure | Purpose |

|---|---|

| AVL Tree | Student record management and efficient searching |

| Hash Table | Efficient record lookup |

| Graph | Course prerequisite relationships |

| Queue | Waiting-list management |

| Linked List | Managing collections of records |

| Stack | Supporting stack-based operations |



\## Main Features



\### 1. Course Catalogue

View and manage course information and prerequisite relationships.



\### 2. Student Management

\- Add and remove student records.

\- Search students by ID.

\- Display students in sorted order.

\- Mark courses as completed.



\### 3. Course Registration

\- Register students in courses.

\- Check prerequisite completion.

\- Enforce credit-hour limits.

\- Detect timetable clashes.

\- Manage course capacity and waiting lists.



\### 4. Planning and Analysis

Analyze prerequisite relationships and check for circular dependencies.



\### 5. Data Persistence

Save project data and load existing datasets.



\## Project Structure



```text

P6\_CourseRegistration/

│

├── data/

│   ├── courses.txt

│   ├── students.txt

│   └── generator.cpp

│

├── docs/

│   └── COMMIT\_PLAN.md

│

├── include/

│   ├── AVLTree.h

│   ├── Course.h

│   ├── CourseGraph.h

│   ├── HashTable.h

│   ├── InputUtils.h

│   ├── LinkedList.h

│   ├── Node.h

│   ├── Queue.h

│   ├── RegistrationSystem.h

│   ├── Stack.h

│   └── Student.h

│

├── src/

│   ├── CatalogManager.cpp

│   ├── Course.cpp

│   ├── CourseGraph.cpp

│   ├── InputUtils.cpp

│   ├── Persistence.cpp

│   ├── RegistrationSystem.cpp

│   ├── Student.cpp

│   ├── main.cpp

│   └── tests/

│       └── test\_runner.cpp

│

├── .gitignore

├── build.bat

└── README.md

```



\## Requirements



\- Windows operating system

\- GCC C++ compiler with C++17 support

\- PowerShell or another terminal



\## Build Instructions



Open PowerShell in the project directory and execute:



```powershell

.\\build.bat

```



This builds the application and its supporting executables.



\## Run the Application



```powershell

.\\registration.exe

```



\## Run Tests



```powershell

.\\run\_tests.exe

```



The test suite covers AVL tree operations, registration validation, credit-hour restrictions, timetable clashes, waiting-list handling, student removal and larger datasets.



\## Sample Dataset



The project includes sample course and student data in the `data/` directory. The application can load these files to demonstrate its functionality.



\## Team



\*\*Group:\*\* G08 (P6)



\*\*Project Members:\*\*

\- Mahad Munir

\- Abdullah Ghaffar

\- Zain Abdullah



\*\*Course:\*\* Data Structures Lab



\*\*Institution:\*\* Air University, Islamabad



\## Project Repository



\[GitHub – Course Registration and Prerequisite Planner](https://github.com/zaineleven/Course-Registration-DSA)



\---



\*Developed as a Data Structures Lab semester project.\*

