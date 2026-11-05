# Flight Management System Using Binary Search Tree (BST)

## Project Description
This is a C++ console-based Flight Management System that uses a Binary Search Tree (BST) to store and manage flight records. Each flight is identified by a unique Flight ID, which is used as the BST key.

## Features
- Insert new flight records.
- Search for a flight using its Flight ID.
- Delete flight records.
- Display all flights in sorted order using inorder traversal.
- Calculate the expected arrival time (ETA) of a flight.
- Determine whether a flight is early, delayed, or on time based on its arrival time.
- Save flight records to `flights.txt`.
- Load previously saved flight records from `flights.txt`.
- Generate an Airline Performance Summary showing the total, scheduled, delayed, and cancelled flights for a selected airline.

## Flight Record Information
Each flight contains:
- Flight ID
- Source
- Destination
- Airline
- Departure Time
- Arrival Time
- Duration
- Ticket Price
- Flight Status

## Technologies Used
- C++
- Binary Search Tree (BST)
- File Handling
- Inorder Traversal
- Tree Insertion, Searching, and Deletion

## How to Run
1. Open the project folder.
2. Compile `main.cpp` using a C++ compiler that supports C++11 or later.
3. Run the compiled program.
4. Use the displayed menu to manage flight records.

### Compile using g++ on Windows
```bash
g++ -std=c++11 main.cpp -o flight-management-system.exe
```

### Run
```bash
.\flight-management-system.exe
```

## Data File
The project uses `flights.txt` to store flight records. A sample file containing fictional test records is included. The program can load existing records and save updated records to this file.

## Author
C++ Data Structures and Algorithms Project
