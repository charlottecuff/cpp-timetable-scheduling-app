# myNTU Timetabling System (C++)

A C++ console application modelled on the Nottingham Trent University student-dashboard timetable. **Admins** manage students, staff, courses, rooms and timetables; **students** log in to view their weekly timetable. Data is stored in a **MySQL** database accessed through **MySQL Connector/C++ 8**.

Originally developed as second-year coursework (module SOFT20091, BSc Mathematics and Computer Science, Nottingham Trent University), March–May 2025. All code in this repository is my own work.

> **Note:** this is university coursework published as a portfolio piece. It is a learning project and is not intended for production use.

---

## The brief

Build a simplified version of the NTU timetabling system as a C++ console application with two interfaces:

- **Admin:** manage modules, student groups, session types, students, lecturers, rooms, and timetables by week (weeks 1–53), and search for timetable conflicts.
- **Student:** view timetables, search them by week, module, room or lecturer, and export them to CSV.

The brief required object-oriented design with inheritance, STL containers and algorithms, input validation, and error and exception handling.

---

## Architecture

```
            ┌──────────────────────────────┐
            │  UI (console menus)          │
            │  login · admin · student     │
            └──────────────┬───────────────┘
                           │
      ┌────────────────────┼────────────────────┐
      │         User (base class)               │
      │   ┌──────────────┬──────────────┐       │
      │   Administrator  Student      Lecturer  │
      └────────────────────┬────────────────────┘
                           │      Course · Timetable
            ┌──────────────▼───────────────┐
            │  Database (data-access layer)│
            └──────────────┬───────────────┘
                           │ MySQL Connector/C++ 8
            ┌──────────────▼───────────────┐
            │  MySQL server                │
            └──────────────────────────────┘
```

| Class | Responsibility |
|---|---|
| `UI` | Console menus, input handling and validation |
| `User` | Base class for login, logout and sign-up |
| `Administrator`, `Student`, `Lecturer` | Inherit from `User`; `Administrator` overrides `login` to also check admin rights (polymorphism) |
| `Course`, `Timetable` | Domain objects for courses and timetable entries |
| `Database` | All MySQL access, using both the classic JDBC-style API and the X DevAPI |

---

## Features

### Implemented
**Authentication**
- Separate login for admins and students/staff, with role checks against the database.
- Student sign-up linked to an existing enrolled student ID.

**Admin console**
- **Students:** enrol (auto-generated student IDs), search, edit, delete, list all.
- **Lecturers / staff:** register (auto-generated staff IDs and email addresses), edit, delete, list all.
- **Courses:** create, edit, delete, list (each course holds six modules and a course leader).
- **Rooms and campus:** add, edit, delete rooms (room number, building, campus, room type), view the whole campus and room status.
- **Student groups:** create a group and assign students to it.
- **Timetable:** create timetable entries for a student group (session type, module, lecturer, campus, building, room, time slot, day).

**Student console**
- Weekly timetable grid (Sunday–Saturday) rendered in the console with colour-coded menu options.

**Code quality**
- OOP with an inheritance hierarchy and polymorphic `login`.
- Input validation helpers (letters-only names, valid study year, valid date of birth).
- `try`/`catch` exception handling around every database operation.
- Parameter binding (`?` placeholders and `.bind()`) for most queries, rather than string concatenation.

### Not yet implemented
These parts of the brief are not complete in this version:
- Editing, deleting, displaying and searching timetable entries (the functions exist as stubs).
- Filling the student timetable grid with sessions from the database.
- Week-number timetables (weeks 1–53) and timetable conflict detection.
- Searching by module, room or lecturer, and CSV export (the export menu option is a placeholder).
- Unit tests.

---

## Security notes

Reviewing my own code with a security mindset, these are the issues I would fix first:

- **Plaintext passwords:** login compares the submitted password directly with the `Password` column, so passwords are stored unhashed. They should be hashed with a slow, salted algorithm such as Argon2 or bcrypt.
- **SQL injection via table names:** `createTimetable` builds `CREATE TABLE TimeTable_<group>` by concatenating the group name into the SQL string. Placeholders cannot bind identifiers, so the group name should be validated against an allow-list. A better design uses one `timetable` table with a `group_id` column instead of a table per group.
- **Hardcoded credentials:** the database user and password are written into the source. They should be loaded from environment variables or a config file excluded from Git.
- **Windows-only console calls:** colour output uses `SetConsoleTextAttribute`, which ties the app to Windows.

---

## Tech stack

- **C++** (Visual Studio 2022 project, MSVC v143, x64)
- **STL**: `string`, `vector`, `unique_ptr`, `iomanip`
- **MySQL** with **MySQL Connector/C++ 8** (classic API and X DevAPI), installed via **vcpkg**
- Windows console API for coloured output

---

## Getting started

### Prerequisites
- Windows with Visual Studio 2022 (Desktop development with C++)
- A running MySQL server on `localhost` (ports 3306 and 33060), for example in Docker
- MySQL Connector/C++ 8 (e.g. `vcpkg install mysql-connector-cpp`)

### Build and run
1. Clone the repository:
   ```bash
   git clone https://github.com/charlottecuff/cpp-timetable-scheduling-app.git
   ```
2. Open `SOFT20092_CWK_myNTU_Timetable/SOFT20092_CWK_myNTU_Timetable.sln` in Visual Studio.
3. Set the database credentials in `Database.cpp` to match your MySQL server, and create the `COMP20121` schema.
4. Build in **Release | x64** and run.

---

## What I learned

- Designing a layered application with a separate UI, domain classes and data-access layer.
- Using inheritance and polymorphism to share login behaviour between user types.
- Connecting C++ to MySQL with both the classic connector API and the newer X DevAPI.
- Validating console input and handling database errors with exceptions.
- Why parameterised queries matter, and where they stop protecting you (identifiers such as table names).

---

## Project structure

```
SOFT20092_CWK_myNTU_Timetable/
├── SOFT20092_CWK_myNTU_Timetable.sln
└── SOFT20092_CWK_myNTU_Timetable/
    ├── SOFT20092_CWK_myNTU_Timetable.cpp   # entry point
    ├── UI.h / UI.cpp                       # console menus and validation
    ├── User.h / User.cpp                   # base user class
    ├── Administrator.*  Student.*  Lecturer.*
    ├── Course.*  Timetable.*
    └── Database.h / Database.cpp           # MySQL data-access layer
```

---

## Author

**Charlotte Cuff**, BSc Mathematics and Computer Science, Nottingham Trent University
[Portfolio](https://charlottecuff.github.io) · [LinkedIn](https://www.linkedin.com/in/charlotte-a-cuff)
