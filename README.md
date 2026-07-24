# Cinema Management System

A comprehensive, console-based **Cinema/Theater Booking and Management System** written in modern C++. The system provides role-based access for Administrators, Staff, and Customers/Members, backed by a lightweight local JSON file database for persistent storage - no external database server required.

The application is built around custom, hand-implemented data structures (AVL Tree, Hash Table, Queue, Max-Heap, Linked List) to manage movies, members, staff, bookings, and feedback efficiently, making it as much a demonstration of core data structures & algorithms as it is a functional booking platform.

---

## Features

### Authentication & Access Control
- **Admin Panel** login with credential-based authentication (`admin.json`)
- **Staff Panel** login supporting multiple staff accounts (`staff.json`)
- **Member/Customer Panel** login via Member ID and PIN (`members.json`)

### Movie Management
- Add, update, remove, and search movies (stored in an **AVL Tree** for fast, balanced, sorted lookups)
- Persisted to and loaded from `movies.json`

### Hall Management
- Manage cinema halls, including seating layout via a **Seat Matrix**
- Persisted to and loaded from `halls.json`

### Booking & Ticketing
- Book, queue, and manage customer bookings (backed by a custom **Queue** structure)
- Support for **VIP Bookings** with priority handling via a **Max-Heap**
- Payment details tracked per booking
- Persisted to and loaded from `bookings.json`

### Member Management
- Membership tiers (e.g., VIP, Platinum, Gold, Silver)
- Fast member lookup using a custom **Hash Table**
- Persisted to and loaded from `members.json`

### Staff Management
- Staff records managed through a dedicated **Staff Hash Table**
- Persisted to and loaded from `staff.json`

### Feedback System
- Customers can submit feedback, stored in a **Linked List** structure
- Persisted to and loaded from `feedbacks.json`

### Unique ID Management
- Centralized `IDManager` to generate and track unique IDs across movies, members, staff, and bookings

### Persistent JSON Storage
- All application data is serialized/deserialized using the [`nlohmann/json`](https://github.com/nlohmann/json) single-header library
- All database files are organized in a dedicated `JSON Files/` directory for clean project structure

---

## Folder Structure

```
Cinema-Management-System/
├── Project/
│   ├── Project.cpp          # Main application source code
│   ├── json.hpp             # C++ JSON library   
│   └── JSON Files/          # Directory for JSON databases
│       ├── admin.json
│       ├── bookings.json
│       ├── feedbacks.json
│       ├── halls.json
│       ├── members.json
│       ├── movies.json
│       └── staff.json
├── Report.pdf               # Project documentation and report
├── requirements.txt
└── README.md
```

---

## Getting Started

### Prerequisites

- A C++17-compatible compiler:
  - **GCC / G++** ≥ 7.0
  - **Clang** ≥ 5.0
  - **MSVC** (Visual Studio 2017 or later)
- The [`json.hpp`](https://github.com/nlohmann/json) single-header library (included in this repository - no additional installation needed)
- No external package manager or build system is required - the project is a single translation unit

### Installation

1. **Clone or download** this repository:
   ```bash
   git clone <repository-url>
   cd Cinema-Management-System
   ```

2. **Verify folder structure** - ensure `json.hpp` sits alongside `Project.cpp`, and that the `JSON Files/` directory (containing all `.json` database files) is present in the same directory as the compiled executable. The application reads from and writes to `JSON Files/*.json` at runtime, so this folder must exist relative to where you run the program.

### Compilation

Compile the project using a C++17-compliant compiler:

```bash
g++ -std=c++17 -O2 -o CinemaSystem Project.cpp
```

**Windows (MSVC / Developer Command Prompt):**
```bash
cl /std:c++17 /EHsc Project.cpp /Fe:CinemaSystem.exe
```

**Windows (MinGW):**
```bash
g++ -std=c++17 -O2 -o CinemaSystem.exe Project.cpp
```

### Running the Application

Make sure you run the executable from the directory that contains the `JSON Files/` folder, then launch it:

```bash
./CinemaSystem
```

On Windows:
```bash
CinemaSystem.exe
```

### Default Credentials

For first-time testing, the following seeded accounts are available:

| Role   | Username / ID | Password / PIN |
|--------|----------------|-----------------|
| Admin  | `admin`        | `admin123`      |
| Staff  | `john`         | `staff123`      |
| Staff  | `sarah`        | `staff456`      |
| Staff  | `mike`         | `staff789`      |
| Member | `10001`        | `1234` (Alice Cooper - VIP) |
| Member | `10002`        | `5678` (Bob Wilson - Platinum) |
| Member | `10003`        | `9012` (Charlie Brown - Gold) |
| Member | `10004`        | `3456` (Diana Prince - Silver) |

> These are default/demo credentials intended for development and testing only. Change or remove them before any production-like use.

---

## Architecture & Data Structures

| Component        | Data Structure Used       | Purpose                                  |
|-------------------|---------------------------|-------------------------------------------|
| Movies            | AVL Tree                  | Balanced, sorted movie catalog            |
| Members           | Hash Table                | O(1) average-case member lookup           |
| Staff             | Hash Table                | O(1) average-case staff lookup            |
| Bookings          | Queue                     | FIFO processing of standard bookings      |
| VIP Bookings      | Max-Heap                  | Priority-based handling of VIP bookings   |
| Seating           | Seat Matrix               | 2D seat availability tracking per hall    |
| Feedback          | Linked List                | Sequential storage of customer feedback   |
| Persistence       | `FileManager` + JSON files | Save/load state across sessions          |
| ID Generation     | `IDManager`                | Unique, collision-free ID assignment      |

---

## Notes

- This project uses local JSON files as a lightweight persistence layer rather than a full relational database - ideal for academic projects, prototypes, and small-scale deployments.
- See `Report.pdf` for full project documentation, design rationale, and additional technical details.
