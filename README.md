# NADRA Management System (C++ / OOP)

A menu-driven console application that registers citizens, generates sample CNIC numbers and stores records permanently using C++ file handling.

> **Disclaimer:** This is an educational simulation. It is not affiliated with or endorsed by NADRA, the Government of Pakistan or any official body. All sample people and CNIC numbers are fictional. Do not enter real personal data.

## Project Description

This project started as my 1st semester university project and was later rebuilt to practise clean Object-Oriented Programming. It manages citizen records through a simple console interface and keeps them in a text file between runs.

## Features

- Register a new citizen
- Automatically generate a unique CNIC number (never reused, even after deletion)
- Search a record by CNIC
- View all registered citizens
- Update a record (press Enter to keep a value)
- Delete a record, with confirmation
- Verify that a CNIC matches a holder's name and date of birth
- Show the total number of registered citizens
- Permanent storage in `citizens.txt`
- Validation of names, dates (including leap years), gender, address, CNIC format and menu choices
- Optional sample records on first run

## OOP Concepts Used

| Concept | Where |
|---|---|
| Classes and objects | `Input`, `Person`, `Citizen`, `CitizenRegistry`, `NadraSystem` |
| Encapsulation | Private data members with public functions |
| Constructors | `Person`, `Citizen`, `CitizenRegistry` |
| Inheritance | `Citizen` is derived from `Person` |
| Polymorphism | Virtual `display()` overridden by `Citizen` |
| Composition | `NadraSystem` has a `CitizenRegistry`, which has a `vector<Citizen>` |

## Project Structure

```
NADRA-Management-System-CPP-OOP/
├── main.cpp        # Complete source code
├── README.md       # Documentation
└── .gitignore      # Files Git should not track
```

`citizens.txt` is created when the program runs.

## Installation and Compilation

**Requirement:** a compiler with C++11 support (GCC/MinGW, Clang or Visual Studio). No external libraries are needed.

```bash
git clone https://github.com/<your-username>/NADRA-Management-System-CPP-OOP.git
cd NADRA-Management-System-CPP-OOP
g++ -std=c++11 -Wall -Wextra main.cpp -o nadra
```

Run on Linux or macOS:

```bash
./nadra
```

Run on Windows (Command Prompt):

```bash
nadra.exe
```

In Visual Studio, create an empty console project, add `main.cpp` and press `Ctrl+F5`. In Dev-C++ or Code::Blocks, enable C++11 in the compiler settings.

## Sample Program Output

```
========================================================
        NADRA MANAGEMENT SYSTEM (Simulation)
========================================================
  1. Register New Citizen
  2. Search Citizen
  3. View All Citizens
  4. Update Citizen Record
  5. Delete Citizen Record
  6. Verify CNIC
  7. Total Registered Citizens
  8. Exit
--------------------------------------------------------
Enter your choice (1-8): 1

--------------------------------------------------------
  REGISTER NEW CITIZEN
--------------------------------------------------------
Full Name                  : Sana Malik
Father Name                : Nadeem Malik
Date of Birth (DD-MM-YYYY) : 31-02-2002
  Invalid date. Use DD-MM-YYYY, not in the future.
Date of Birth (DD-MM-YYYY) : 17-06-2002
Gender (M/F/O)             : f
Address                    : House 5, Satellite Town, Rawalpindi

Citizen registered successfully. CNIC: 99999-0000004-8
```

Searching for that CNIC (menu option 2):

```
Enter CNIC (12345-1234567-1): 99999-0000004-8
--------------------------------------------------------
  CNIC Number   : 99999-0000004-8
  Full Name     : Sana Malik
  Father Name   : Nadeem Malik
  Date of Birth : 17-06-2002
  Gender        : Female
  Address       : House 5, Satellite Town, Rawalpindi
--------------------------------------------------------
```

## CNIC Format Used

`99999-SSSSSSS-G`

- `99999`: a made-up area code
- `SSSSSSS`: a serial number that increases with each registration
- `G`: odd for male, even for female, any digit for other

A CNIC stays the same when a record is updated.

## Data File Format

```
NEXT|5
99999-0000001-3|Ahmed Raza|Muhammad Aslam|14-03-2001|Male|House 12, Street 4, G-9/1, Islamabad
```

The first line stores the next serial number. Each following line is one citizen.

## Limitations and Future Ideas

- Records are stored as plain text without encryption
- No login or user roles
- Designed for one user at a time
- Possible additions: search by name, record expiry dates, splitting the classes into header files

## Author

Ibrar Azam Safi, BS Software Engineering
