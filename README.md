# Airport Management System

## Project Overview

The Airport Management System is a menu-driven application developed in C++ as a Data Structures and Algorithms semester project. It simulates airport operations by managing flight records, prioritizing flights for takeoff, and finding connecting routes between airports.

The project demonstrates the practical implementation and integration of three major data structures:

- Binary Search Tree (BST)
- Max-Heap (Priority Queue)
- Graph (Adjacency List)

Each data structure performs a specific task within the system while working together to maintain consistency and support efficient airport operations.

## Project Objectives

- Maintain an organized database of flight records.
- Perform efficient flight searching, insertion, deletion and updating.
- Manage flight departures according to priority.
- Handle emergency flights and flight delays.
- Maintain synchronization between different data structures.
- Find direct and connecting routes between airports.
- Preserve flight records using file handling.
- Demonstrate the practical application of data structures and algorithms.

## Phase 1: Flight Database Management — Binary Search Tree

The Binary Search Tree serves as the master flight database. Each flight is stored in a node using its unique Flight ID as the key.

### Flight Information

Each flight record contains:

- Flight ID
- Source airport
- Destination airport
- Airline
- Departure time
- Flight duration
- Ticket price
- Flight status
- Delay minutes
- Priority score

### Main Features

- Insert new flight records.
- Search for flights using Flight ID.
- Update existing flight information.
- Delete or cancel flights.
- Display flights in ascending order of Flight ID.
- Calculate estimated arrival time.
- Generate airline performance summaries.
- Maintain historical records of cancelled flights.

### Algorithms Used

- BST Insertion
- BST Search
- BST Deletion
- Tree Minimum
- Transplant
- Inorder Tree Traversal

The BST provides an organized structure for managing flight information and allows efficient searching and modification of records.

## Phase 2: Runway Command System — Max-Heap

The runway command system uses an array-based Max-Heap to implement a priority queue for departing flights.

Unlike a normal queue, flights are not necessarily cleared according to their arrival order. Instead, flights with higher priority are cleared first.

### Flight Priority System

| Flight Status | Base Priority |
|---|---:|
| Emergency | 300 |
| Delayed | 200 |
| Scheduled | 100 |

The priority score is calculated using:

**Priority Score = Base Priority + Delay Minutes**

Emergency flights retain their emergency status when their delay information is updated.

When two flights have the same priority score, departure time and Flight ID are used as tie-breaking criteria.

### Main Features

- Add flights to the departure queue.
- Build and maintain a Max-Heap.
- View the next flight scheduled for takeoff.
- Update flight delays and priority scores.
- Handle emergency flights.
- Clear the highest-priority flight for takeoff.
- Display flights in the departure queue.
- Synchronize updated flight information with the BST.

### Algorithms Used

- MAX-HEAPIFY
- BUILD-MAX-HEAP
- HEAP-MAXIMUM
- HEAP-EXTRACT-MAX
- HEAP-INCREASE-KEY
- MAX-HEAP-INSERT
- Heap Priority Update

The Max-Heap ensures that the highest-priority flight remains at the root and can be accessed efficiently.

## Phase 3: Airport Network and Route Finder — Graph

The airport network is represented using a directed graph implemented through adjacency lists.

Airports represent vertices, while flights between airports represent directed edges. Each edge contains the corresponding Flight ID.

For example:

Lahore → Karachi → Islamabad

This represents a connecting route from Lahore to Islamabad through Karachi.

### Graph Representation

- Vertices: Airports or cities.
- Edges: Available flights between airports.
- Edge labels: Flight IDs.
- Representation: Adjacency lists.
- Graph type: Directed graph.

The graph is constructed using flights available in the departure heap, with flight information obtained from the master database.

### Main Features

- Construct the airport network dynamically.
- Display airports and their connections.
- Find routes between source and destination airports.
- Find routes with the minimum number of flight legs using BFS.
- Explore alternative connecting routes using DFS.
- Display corresponding Flight IDs along a route.
- Handle cyclic connections without infinite traversal.
- Identify unreachable destinations.

### Breadth-First Search (BFS)

BFS explores airports level by level using a queue.

It is used to find a route containing the minimum number of flight legs between two airports.

The algorithm maintains distance, parent and Flight ID information to reconstruct the route from the destination back to the source.

### Depth-First Search (DFS)

DFS explores a route as deeply as possible before backtracking.

It is used to explore alternative connecting routes between airports. Visited-state tracking prevents repeated airports within a route and avoids infinite traversal in cyclic graphs.

## System Integration

All three data structures are integrated to form a complete airport management system.

### Binary Search Tree

Acts as the master database containing flight information.

### Max-Heap

Acts as the active departure queue containing flights waiting for takeoff.

### Graph

Represents available airport connections based on flights in the departure queue.

### Integration Workflow

1. Flight records are loaded into the BST.
2. Departure records are loaded into the Max-Heap.
3. Heap records are checked against the master database.
4. The airport graph is constructed using available departure flights.
5. Updates to flight information are synchronized between the relevant data structures.
6. Cancelled flights are removed from active operations.
7. Flights cleared for takeoff are removed from the departure queue while their master records are retained.

This integration helps maintain consistency while allowing each data structure to perform its specialized function.

## File Handling

The system uses text files to preserve flight information between program executions.

### flights.txt

Stores the master flight database used by the Binary Search Tree.

### priority_flights.txt

Stores flights belonging to the runway departure queue.

### Loading Data

When the program starts:

1. Flight records are read from flights.txt.
2. Records are inserted into the BST.
3. Departure records are read from priority_flights.txt.
4. Records are stored in the heap array.
5. BUILD-MAX-HEAP is called to establish the heap property.
6. The airport graph is constructed dynamically.

### Saving Data

Updated flight records are written back to their respective files to maintain data persistence.

The graph does not require a separate storage file because it is generated from existing flight records.

## Time Complexity Analysis

| Data Structure | Operation | Time Complexity |
|---|---|---|
| BST | Search | O(h) |
| BST | Insertion | O(h) |
| BST | Deletion | O(h) |
| BST | Inorder Traversal | O(n) |
| Max-Heap | Heapify | O(log n) |
| Max-Heap | Build Heap | O(n) |
| Max-Heap | Insert | O(log n) |
| Max-Heap | Extract Maximum | O(log n) |
| Max-Heap | View Maximum | O(1) |
| Max-Heap | Search by Flight ID | O(n) |
| Max-Heap | Priority Adjustment at Known Index | O(log n) |
| Graph | BFS | O(V + E) |
| Graph | Standard DFS | O(V + E) |

Where:

- n = Number of flight records
- h = Height of the Binary Search Tree
- V = Number of airports
- E = Number of flight connections

BST operations take O(log n) when the tree is balanced and O(n) in the worst case when the tree becomes skewed.

Searching for a flight in the heap and then updating its priority takes O(n) overall because the flight must first be located.

Finding all possible simple routes using DFS and backtracking may require exponential time, unlike a standard DFS traversal.

## Error Handling and Validation

The system handles various situations, including:

- Duplicate Flight IDs.
- Invalid Flight IDs.
- Empty departure queues.
- Flights missing from the master database.
- Invalid airport names.
- Unreachable destinations.
- Cyclic airport connections.
- Changes in flight priority.
- Cancelled flights.

## Technologies Used

- Programming Language: C++
- Development Environment: Visual Studio Code
- Data Storage: Text Files
- Programming Approach: Structured and Modular Programming
- Algorithm Reference: Introduction to Algorithms (CLRS)

## How to Run the Project

1. Download or clone the project.
2. Open the project folder in Visual Studio Code.
3. Ensure that a C++ compiler is installed.
4. Place flights.txt and priority_flights.txt in the program's working directory.
5. Compile and execute the C++ source file.
6. Use the menu-driven interface to access the available features.

Compilation command:

`g++ main.cpp -o airport`

Execution command on Windows:

`.\airport.exe`

## Learning Outcomes

Through the development of this project, the following concepts were practically implemented:

- Dynamic memory allocation.
- Pointers and linked structures.
- Binary Search Tree operations.
- Array-based heap implementation.
- Priority queues.
- Graph representation using adjacency lists.
- Breadth-First Search.
- Depth-First Search and backtracking.
- File handling and data persistence.
- Data structure synchronization.
- Algorithm efficiency and time complexity analysis.
- Modular programming and problem-solving.

## Future Improvements

- Implement a self-balancing BST to improve worst-case performance.
- Introduce weighted graphs for finding the cheapest or fastest routes.
- Implement Dijkstra's algorithm for weighted shortest-path calculations.
- Introduce multiple runway management.
- Replace text files with a database management system.
- Develop a graphical user interface.
- Introduce real-time flight scheduling and tracking.

## Conclusion

The Airport Management System demonstrates how multiple data structures can be integrated to solve a practical management problem.

The Binary Search Tree provides organized flight record management, the Max-Heap ensures priority-based runway operations, and the Graph enables airport connectivity and route finding.

By combining these data structures with file handling and synchronization techniques, the project provides a structured simulation of airport operations while demonstrating the importance of selecting appropriate data structures for different computational problems.

## References

- Thomas H. Cormen, Charles E. Leiserson, Ronald L. Rivest and Clifford Stein — Introduction to Algorithms (CLRS).
- Data Structures and Algorithms course lectures and laboratory material.

---

**Developed as a Data Structures and Algorithms Semester Project.**