# Flight Management System – Phase 2

## Project Overview
This project is the second phase of a Flight Management System developed in C++. It uses a **Max-Heap data structure** to manage flights according to their departure priority.

The system assigns priority scores to flights based on their status and delay time. Emergency flights receive the highest priority, followed by delayed flights and scheduled flights.

## Features

- **Add Flight:** Register flights in the departure queue.
- **View Next Flight:** Display the flight with the highest priority.
- **Clear Flight:** Remove a specific flight from the departure queue using its ID.
- **Declare Emergency:** Change a flight's status to Emergency and update its priority.
- **Update Delay:** Update a flight's delay time and recalculate its priority.
- **Display Departure Board:** Display all flights in priority order without modifying the original heap.
- **Save Flights:** Store flight records in a text file.
- **Load Flights:** Retrieve saved flight records and rebuild the Max-Heap.

## Priority System

The system calculates flight priority using the following rules:

| Flight Status | Priority Score |
|---|---|
| Emergency | 300 + Delay Minutes |
| Delayed | 200 + Delay Minutes |
| Scheduled | 100 |

### Tie-Breaking Rules
When two flights have the same priority score:
1. The flight with the earlier departure time comes first.
2. If departure times are also equal, the flight with the smaller Flight ID comes first.

## Data Structures Used

**Max-Heap**
- Maintains flights according to their priority.
- Uses `heapifyUp()` and `heapifyDown()` to maintain the heap property.
- Provides efficient access to the highest-priority flight.

**Array**
- Stores flight records in the Max-Heap.

## File Handling
Flight records are saved in:

`priority_flights.txt`

The file stores:
- Flight ID
- Source and destination
- Airline
- Departure and arrival times
- Duration and price
- Flight status
- Delay minutes

Priority scores are recalculated when records are loaded.

## Technologies Used
- C++
- Object-Oriented Programming
- Max-Heap
- Arrays
- File Handling

## How to Run

1. Clone or download this repository.
2. Open the project in a C++ IDE or editor.
3. Compile the `.cpp` file using a C++ compiler.
4. Run the executable.
5. Use the menu to manage flights.

Example compilation using g++:

```bash
g++ main.cpp -o FlightManagement
```

Run:

```bash
./FlightManagement
```

On Windows:

```bash
FlightManagement.exe
```

## Project Information
**Project:** Flight Management System – Phase 2  
**Language:** C++  
**Main Data Structure:** Max-Heap  
**Purpose:** Managing departure flights according to priority.
