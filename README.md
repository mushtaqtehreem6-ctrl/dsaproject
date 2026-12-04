# Flight Management System – Combined Phase 1, Phase 2 and Phase 3

## Project overview
This C++ project combines all three course modules:

- **Module 1 – BST Flight Database:** stores master flight records by Flight ID.
- **Module 2 – Runway Command (Max-Heap):** stores flights currently waiting for takeoff and selects the next flight by priority.
- **Module 3 – Airport Network (Graph):** builds a directed airport network from flights currently in the heap and finds routes using BFS and DFS.

## Required files
- `main.cpp` – complete C++ source code.
- `flights.txt` – master BST flight records.
- `priority_flights.txt` – flights currently registered in the runway queue.
- `README.md` – this document.
- `Testing_Report.pdf` – test plan and expected checks.

No additional header files are required.

## Header files and coding approach
The program uses only:
```cpp
#include <iostream>
#include <fstream>
```
It uses simple structures, arrays, loops, pointers, and functions. It does not use `vector`, `string`, `sstream`, `algorithm`, or other library headers.

## How to compile and run
### Windows (MinGW g++)
Open Command Prompt in this folder:
```bash
g++ main.cpp -o FlightManagementSystem
FlightManagementSystem.exe
```

### Code::Blocks / Dev-C++ / Visual Studio
Create or open a C++ console project, add `main.cpp`, and make sure the working directory contains both text files. Build and run.

**Important:** Keep `flights.txt` and `priority_flights.txt` in the program's working directory. The program reads and writes these exact filenames.

## Menu guide
### Module 1 – Flight Database (BST)
1. Add New Flight
2. Search Flight by ID
3. Delete Flight by ID
4. Display All Flights (ascending Flight ID)
5. Calculate Flight Duration and ETA
6. Surprise Feature – Search Flights by Airline
7. Save Flights to File
8. Load Flights from File

### Module 2 – Runway Command (Max-Heap)
9. Register Flight in Runway Queue
10. View Next Flight
11. Clear Flight for Takeoff
12. Declare Emergency
13. Report Flight Delay
14. Display Departure Board

### Module 3 – Airport Network (Graph)
15. Display Airport Network
16. Reachable Airports (BFS)
17. Fewest-Leg Route (BFS)
18. Find All Routes (DFS)

Additional integration options:
19. Cancel Flight (removes from BST and heap; graph is rebuilt)
20. Save Both Files
0. Save and Exit

## Data format
Both text files use one comma-separated record per line, with these fields:
`FlightID,Source,Destination,Airline,Departure,Arrival,DurationHours,TicketPrice,Status,DelayMinutes,PriorityScore`

Example:
`201,Lahore,Karachi,PIA,09:30,11:15,1.75,18000,Scheduled,0,100`

Use one-word airport and airline names (no spaces or commas) because this simple file reader uses commas as separators and console input uses `cin`.

## Priority rules
- Emergency: base score 300 + delay minutes.
- Delayed: base score 200 + delay minutes.
- Scheduled: base score 100.
- Delay total cannot exceed 99 minutes.
- Higher score goes first.
- If scores match, earlier departure time goes first.
- If departure times also match, lower Flight ID goes first.

The user enters only the additional delay. The program calculates the priority score.

## Important integration behaviour
- A flight must exist in the BST before it can be registered in the heap.
- A duplicate Flight ID cannot be inserted in the BST or registered twice in the heap.
- The graph is rebuilt from the current heap, so only waiting flights create graph edges.
- Clearing a flight removes it from the heap and graph but keeps its BST master record.
- Deleting/cancelling a flight removes it from both BST and heap; rebuilding the graph removes its edge.
- The departure board uses a copy of the heap, so displaying it does not change the actual queue.
- At startup, the BST is loaded first, then the heap; graph construction follows from the heap.

## Test data
The supplied files contain the 18 records (201–218) from the Phase 2 and Phase 3 project specifications. The Phase 3 route tests use all 18 flights initially registered.

## Notes
- `flights.txt` is the master database.
- `priority_flights.txt` is the current runway waiting list. A flight cleared for takeoff remains in `flights.txt` but is removed from `priority_flights.txt` when the program saves.
- Choose **0. Save and Exit** before closing the program so that both files are updated.
