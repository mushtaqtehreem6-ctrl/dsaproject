#include <iostream>
#include <fstream>
using namespace std;

struct Flight
{
    int id;
    char source[30];
    char destination[30];
    char airline[30];
    char depTime[10];
    char arrTime[10];
    float duration;       // Hours, for example 1.75
    int price;
    char status[20];
    int delay;
    int priority;
};

struct Node
{
    Flight data;
    Node* left;
    Node* right;
};

struct Heap
{
    Flight a[100];
    int size;
};

Node* root = NULL;

// -------------------- BASIC HELPERS --------------------

bool sameText(char a[], const char b[])
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        if (a[i] != b[i])
            return false;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

void copyText(char destination[], const char source[])
{
    int i = 0;
    while (source[i] != '\0' && i < 28)
    {
        destination[i] = source[i];
        i++;
    }
    destination[i] = '\0';
}

int textToInt(char text[])
{
    int number = 0;
    int i = 0;
    while (text[i] >= '0' && text[i] <= '9')
    {
        number = number * 10 + (text[i] - '0');
        i++;
    }
    return number;
}

float textToFloat(char text[])
{
    float number = 0;
    float place = 0.1f;
    int i = 0;
    while (text[i] != '\0' && text[i] != '.')
    {
        if (text[i] >= '0' && text[i] <= '9')
            number = number * 10 + (text[i] - '0');
        i++;
    }
    if (text[i] == '.')
    {
        i++;
        while (text[i] != '\0')
        {
            if (text[i] >= '0' && text[i] <= '9')
            {
                number = number + (text[i] - '0') * place;
                place = place / 10;
            }
            i++;
        }
    }
    return number;
}

int timeToMinutes(char time[])
{
    int hour = (time[0] - '0') * 10 + (time[1] - '0');
    int minute = (time[3] - '0') * 10 + (time[4] - '0');
    return hour * 60 + minute;
}

void minutesToTime(int minutes, char answer[])
{
    minutes = minutes % 1440;
    int hour = minutes / 60;
    int minute = minutes % 60;
    answer[0] = '0' + hour / 10;
    answer[1] = '0' + hour % 10;
    answer[2] = ':';
    answer[3] = '0' + minute / 10;
    answer[4] = '0' + minute % 10;
    answer[5] = '\0';
}

int getPriority(Flight f)
{
    if (sameText(f.status, "Emergency"))
        return 300 + f.delay;
    if (sameText(f.status, "Delayed"))
        return 200 + f.delay;
    return 100;
}

bool isHigher(Flight a, Flight b)
{
    if (a.priority != b.priority)
        return a.priority > b.priority;

    if (timeToMinutes(a.depTime) != timeToMinutes(b.depTime))
        return timeToMinutes(a.depTime) < timeToMinutes(b.depTime);

    return a.id < b.id;
}

void showFlight(Flight f)
{
    cout << "\nFlight ID: " << f.id
        << "\nSource: " << f.source
        << "\nDestination: " << f.destination
        << "\nAirline: " << f.airline
        << "\nDeparture: " << f.depTime
        << "\nScheduled Arrival: " << f.arrTime
        << "\nDuration: " << f.duration << " hours"
        << "\nTicket Price: PKR " << f.price
        << "\nStatus: " << f.status
        << "\nDelay: " << f.delay << " minutes"
        << "\nPriority Score: " << f.priority << "\n";
}

// -------------------- MODULE 1: BST --------------------

Node* searchFlight(Node* r, int id)
{
    if (r == NULL || r->data.id == id)
        return r;
    if (id < r->data.id)
        return searchFlight(r->left, id);
    return searchFlight(r->right, id);
}

Node* insertFlight(Node* r, Flight f)
{
    if (r == NULL)
    {
        Node* n = new Node;
        n->data = f;
        n->left = NULL;
        n->right = NULL;
        return n;
    }
    if (f.id < r->data.id)
        r->left = insertFlight(r->left, f);
    else if (f.id > r->data.id)
        r->right = insertFlight(r->right, f);
    return r;
}

Node* smallestNode(Node* r)
{
    while (r != NULL && r->left != NULL)
        r = r->left;
    return r;
}

Node* deleteFlight(Node* r, int id)
{
    if (r == NULL)
        return NULL;

    if (id < r->data.id)
        r->left = deleteFlight(r->left, id);
    else if (id > r->data.id)
        r->right = deleteFlight(r->right, id);
    else
    {
        if (r->left == NULL)
        {
            Node* temp = r->right;
            delete r;
            return temp;
        }
        if (r->right == NULL)
        {
            Node* temp = r->left;
            delete r;
            return temp;
        }
        Node* temp = smallestNode(r->right);
        r->data = temp->data;
        r->right = deleteFlight(r->right, temp->data.id);
    }
    return r;
}

void displayFlights(Node* r)
{
    if (r == NULL)
        return;
    displayFlights(r->left);
    showFlight(r->data);
    displayFlights(r->right);
}

void searchByAirline(Node* r, char airline[])
{
    if (r == NULL)
        return;
    searchByAirline(r->left, airline);
    if (sameText(r->data.airline, airline))
        showFlight(r->data);
    searchByAirline(r->right, airline);
}

void showETA(Node* r)
{
    if (r == NULL)
        return;

    showETA(r->left);

    int eta = timeToMinutes(r->data.depTime) + (int)(r->data.duration * 60 + 0.5f);
    char etaText[10];
    minutesToTime(eta, etaText);

    int scheduled = timeToMinutes(r->data.arrTime);
    int calculated = eta % 1440;

    cout << "\nFlight " << r->data.id
        << " | Calculated ETA: " << etaText
        << " | Scheduled Arrival: " << r->data.arrTime
        << " | ";

    if (calculated == scheduled)
        cout << "On-Time\n";
    else if (calculated < scheduled)
        cout << "Early\n";
    else
        cout << "Delayed\n";

    showETA(r->right);
}

Flight inputFlight()
{
    Flight f;
    cout << "Enter Flight ID: ";
    cin >> f.id;
    cout << "Enter Source (one word): ";
    cin >> f.source;
    cout << "Enter Destination (one word): ";
    cin >> f.destination;
    cout << "Enter Airline (one word): ";
    cin >> f.airline;
    cout << "Enter Departure Time (HH:MM): ";
    cin >> f.depTime;
    cout << "Enter Arrival Time (HH:MM): ";
    cin >> f.arrTime;
    cout << "Enter Duration in hours (example 1.75): ";
    cin >> f.duration;
    cout << "Enter Ticket Price: ";
    cin >> f.price;

    copyText(f.status, "Scheduled");
    f.delay = 0;
    f.priority = 100;
    return f;
}

// -------------------- FILE HANDLING --------------------

void saveBST(Node* r, ofstream& file)
{
    if (r == NULL)
        return;

    saveBST(r->left, file);
    file << r->data.id << ","
        << r->data.source << ","
        << r->data.destination << ","
        << r->data.airline << ","
        << r->data.depTime << ","
        << r->data.arrTime << ","
        << r->data.duration << ","
        << r->data.price << ","
        << r->data.status << ","
        << r->data.delay << ","
        << r->data.priority << "\n";
    saveBST(r->right, file);
}

void saveFiles(Node* r, Heap& h)
{
    ofstream bstFile("flights.txt");
    ofstream heapFile("priority_flights.txt");

    if (!bstFile || !heapFile)
    {
        cout << "Could not open one or both files for saving.\n";
        return;
    }

    saveBST(r, bstFile);

    for (int i = 0; i < h.size; i++)
    {
        Flight f = h.a[i];
        heapFile << f.id << ","
            << f.source << ","
            << f.destination << ","
            << f.airline << ","
            << f.depTime << ","
            << f.arrTime << ","
            << f.duration << ","
            << f.price << ","
            << f.status << ","
            << f.delay << ","
            << f.priority << "\n";
    }

    bstFile.close();
    heapFile.close();
    cout << "Both files saved successfully.\n";
}

// Reads one comma-separated flight record.
// Fields: ID, source, destination, airline, departure, arrival,
// duration-hours, price, status, delay, priority.
bool readFlightLine(ifstream& file, Flight& f)
{
    char line[300];
    if (!file.getline(line, 300))
        return false;

    char fields[11][40];
    int field = 0;
    int pos = 0;

    for (int i = 0; i < 11; i++)
        fields[i][0] = '\0';

    for (int i = 0; line[i] != '\0'; i++)
    {
        if (line[i] == ',')
        {
            field++;
            pos = 0;
            if (field >= 11)
                return false;
        }
        else
        {
            if (pos < 38)
            {
                fields[field][pos] = line[i];
                pos++;
                fields[field][pos] = '\0';
            }
        }
    }

    if (field != 10)
        return false;

    f.id = textToInt(fields[0]);
    copyText(f.source, fields[1]);
    copyText(f.destination, fields[2]);
    copyText(f.airline, fields[3]);
    copyText(f.depTime, fields[4]);
    copyText(f.arrTime, fields[5]);
    f.duration = textToFloat(fields[6]);
    f.price = textToInt(fields[7]);
    copyText(f.status, fields[8]);
    f.delay = textToInt(fields[9]);
    f.priority = textToInt(fields[10]);
    return true;
}

void loadBST()
{
    ifstream file("flights.txt");
    if (!file)
    {
        cout << "flights.txt not found. A new database will be created.\n";
        return;
    }

    Flight f;
    int loaded = 0;
    while (readFlightLine(file, f))
    {
        if (searchFlight(root, f.id) == NULL)
        {
            f.priority = getPriority(f);
            root = insertFlight(root, f);
            loaded++;
        }
    }
    file.close();
    cout << loaded << " flight record(s) loaded into BST.\n";
}

// -------------------- MODULE 2: MAX-HEAP --------------------

int findInHeap(Heap& h, int id)
{
    for (int i = 0; i < h.size; i++)
        if (h.a[i].id == id)
            return i;
    return -1;
}

void swapFlights(Flight& a, Flight& b)
{
    Flight temp = a;
    a = b;
    b = temp;
}

void moveUp(Heap& h, int i)
{
    while (i > 0)
    {
        int p = (i - 1) / 2;
        if (isHigher(h.a[i], h.a[p]))
        {
            swapFlights(h.a[i], h.a[p]);
            i = p;
        }
        else
            break;
    }
}

void moveDown(Heap& h, int i)
{
    while (true)
    {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int best = i;

        if (left < h.size && isHigher(h.a[left], h.a[best]))
            best = left;
        if (right < h.size && isHigher(h.a[right], h.a[best]))
            best = right;

        if (best == i)
            break;

        swapFlights(h.a[i], h.a[best]);
        i = best;
    }
}

void fixHeap(Heap& h)
{
    for (int i = h.size / 2 - 1; i >= 0; i--)
        moveDown(h, i);
}

bool addToHeap(Heap& h, Flight f)
{
    if (h.size >= 100)
    {
        cout << "Runway queue is full.\n";
        return false;
    }
    if (findInHeap(h, f.id) != -1)
    {
        cout << "This flight is already registered in the runway queue.\n";
        return false;
    }

    f.priority = getPriority(f);
    h.a[h.size] = f;
    moveUp(h, h.size);
    h.size++;
    return true;
}

void removeFromHeap(Heap& h, int id)
{
    int place = findInHeap(h, id);
    if (place == -1)
        return;

    h.a[place] = h.a[h.size - 1];
    h.size--;

    if (place < h.size)
    {
        if (place > 0 && isHigher(h.a[place], h.a[(place - 1) / 2]))
            moveUp(h, place);
        else
            moveDown(h, place);
    }
}

void loadHeap(Heap& h)
{
    ifstream file("priority_flights.txt");
    if (!file)
    {
        cout << "priority_flights.txt not found. Runway queue is empty.\n";
        return;
    }

    Flight f;
    int loaded = 0;

    while (readFlightLine(file, f))
    {
        Node* found = searchFlight(root, f.id);

        if (found == NULL)
        {
            cout << "Skipping heap flight " << f.id << ": ID is not in BST.\n";
        }
        else if (findInHeap(h, f.id) == -1 && h.size < 100)
        {
            // The heap file is the current waiting-state record.
            copyText(found->data.status, f.status);
            found->data.delay = f.delay;
            found->data.priority = getPriority(found->data);
            f = found->data;
            h.a[h.size] = f;
            h.size++;
            loaded++;
        }
    }

    file.close();
    fixHeap(h);
    cout << loaded << " flight(s) loaded into runway heap.\n";
}

void registerFlight(Node* r, Heap& h)
{
    int id;
    cout << "Enter Flight ID to register: ";
    cin >> id;

    Node* found = searchFlight(r, id);
    if (found == NULL)
    {
        cout << "Flight ID does not exist in the BST. Register rejected.\n";
        return;
    }
    if (findInHeap(h, id) != -1)
    {
        cout << "Flight is already in the runway queue.\n";
        return;
    }

    if (addToHeap(h, found->data))
        cout << "Flight registered in runway queue.\n";
}

void viewNextFlight(Heap& h)
{
    if (h.size == 0)
    {
        cout << "Runway queue is empty.\n";
        return;
    }
    cout << "Next flight for takeoff:\n";
    showFlight(h.a[0]);
}

void clearNextFlight(Heap& h)
{
    if (h.size == 0)
    {
        cout << "No flights are waiting.\n";
        return;
    }
    int id = h.a[0].id;
    cout << "Flight " << id << " is cleared for takeoff.\n";
    removeFromHeap(h, id);
    // The BST record is deliberately kept.
}

void declareEmergency(Node* r, Heap& h)
{
    int id;
    cout << "Enter Flight ID: ";
    cin >> id;

    Node* found = searchFlight(r, id);
    int place = findInHeap(h, id);

    if (found == NULL || place == -1)
    {
        cout << "Flight is not waiting in the runway queue.\n";
        return;
    }
    if (sameText(found->data.status, "Emergency"))
    {
        cout << "This flight is already an Emergency.\n";
        return;
    }

    copyText(found->data.status, "Emergency");
    found->data.priority = getPriority(found->data);
    h.a[place] = found->data;
    fixHeap(h);
    cout << "Emergency declared. Flight priority increased.\n";
}

void reportDelay(Node* r, Heap& h)
{
    int id, minutes;
    cout << "Enter Flight ID: ";
    cin >> id;

    Node* found = searchFlight(r, id);
    int place = findInHeap(h, id);

    if (found == NULL || place == -1)
    {
        cout << "Flight is not waiting in the runway queue.\n";
        return;
    }

    cout << "Enter additional delay minutes (1 to 99 total): ";
    cin >> minutes;

    if (minutes <= 0)
    {
        cout << "Delay must be at least 1 minute.\n";
        return;
    }
    if (found->data.delay + minutes > 99)
    {
        cout << "Rejected: total delay cannot exceed 99 minutes.\n";
        return;
    }

    found->data.delay += minutes;
    if (!sameText(found->data.status, "Emergency"))
        copyText(found->data.status, "Delayed");

    found->data.priority = getPriority(found->data);
    h.a[place] = found->data;
    fixHeap(h);
    cout << "Delay and priority updated.\n";
}

void displayBoard(Heap h)
{
    if (h.size == 0)
    {
        cout << "Runway queue is empty.\n";
        return;
    }

    cout << "\n========== DEPARTURE BOARD ==========\n";
    int position = 1;
    while (h.size > 0)
    {
        cout << "\nPosition: " << position
            << " | Flight ID: " << h.a[0].id
            << " | Destination: " << h.a[0].destination
            << " | Airline: " << h.a[0].airline
            << " | Status: " << h.a[0].status
            << " | Score: " << h.a[0].priority << "\n";

        int id = h.a[0].id;
        removeFromHeap(h, id);
        position++;
    }
    // h is a local copy, so the real queue is unchanged.
}

// -------------------- MODULE 3: AIRPORT GRAPH --------------------

char airports[100][30];
int airportCount = 0;
int edgeFrom[100], edgeTo[100], edgeFlightID[100];
int edgeCount = 0;
int adjacency[100][100];
int adjacencyCount[100];

int findAirport(char name[])
{
    for (int i = 0; i < airportCount; i++)
        if (sameText(airports[i], name))
            return i;
    return -1;
}

int addAirport(char name[])
{
    int place = findAirport(name);
    if (place != -1)
        return place;
    if (airportCount >= 100)
        return -1;

    copyText(airports[airportCount], name);
    airportCount++;
    return airportCount - 1;
}

void buildGraph(Heap& h)
{
    airportCount = 0;
    edgeCount = 0;

    for (int i = 0; i < 100; i++)
        adjacencyCount[i] = 0;

    for (int i = 0; i < h.size; i++)
    {
        Node* flight = searchFlight(root, h.a[i].id);
        if (flight == NULL)
        {
            cout << "Skipping heap entry " << h.a[i].id
                << ": no matching BST record.\n";
            continue;
        }

        int from = addAirport(flight->data.source);
        int to = addAirport(flight->data.destination);

        if (from == -1 || to == -1 || edgeCount >= 100)
            continue;

        int e = edgeCount;
        edgeFrom[e] = from;
        edgeTo[e] = to;
        edgeFlightID[e] = flight->data.id;
        edgeCount++;
        adjacency[from][adjacencyCount[from]] = e;
        adjacencyCount[from]++;
    }

    // Sort every airport's outgoing edges by Flight ID.
    for (int i = 0; i < airportCount; i++)
    {
        for (int j = 0; j < adjacencyCount[i] - 1; j++)
        {
            for (int k = j + 1; k < adjacencyCount[i]; k++)
            {
                int a = adjacency[i][j];
                int b = adjacency[i][k];
                if (edgeFlightID[a] > edgeFlightID[b])
                {
                    int temp = adjacency[i][j];
                    adjacency[i][j] = adjacency[i][k];
                    adjacency[i][k] = temp;
                }
            }
        }
    }
}

void displayNetwork()
{
    cout << "\n========== AIRPORT NETWORK ==========\n";
    for (int i = 0; i < airportCount; i++)
    {
        cout << "\n" << airports[i] << ":\n";
        if (adjacencyCount[i] == 0)
            cout << "  No outgoing flights.\n";

        for (int j = 0; j < adjacencyCount[i]; j++)
        {
            int e = adjacency[i][j];
            cout << "  Flight " << edgeFlightID[e]
                << " -> " << airports[edgeTo[e]] << "\n";
        }
    }
}

void reachableAirports()
{
    char source[30];
    cout << "Enter starting airport: ";
    cin >> source;

    int start = findAirport(source);
    if (start == -1)
    {
        cout << "Airport not found.\n";
        return;
    }

    int visited[100] = { 0 };
    int queue[100];
    int front = 0, rear = 0;

    queue[rear++] = start;
    visited[start] = 1;

    cout << "Airports reachable from " << source << ":\n";
    while (front < rear)
    {
        int current = queue[front++];
        if (current != start)
            cout << airports[current] << "\n";

        for (int i = 0; i < adjacencyCount[current]; i++)
        {
            int e = adjacency[current][i];
            int next = edgeTo[e];
            if (!visited[next])
            {
                visited[next] = 1;
                queue[rear++] = next;
            }
        }
    }
}

void fewestLegRoute()
{
    char source[30], destination[30];
    cout << "Enter source airport: ";
    cin >> source;
    cout << "Enter destination airport: ";
    cin >> destination;

    int start = findAirport(source);
    int finish = findAirport(destination);
    if (start == -1 || finish == -1)
    {
        cout << "Airport not found.\n";
        return;
    }

    int parent[100], distance[100], parentFlight[100];
    int queue[100];
    for (int i = 0; i < airportCount; i++)
    {
        parent[i] = -1;
        distance[i] = -1;
        parentFlight[i] = -1;
    }

    int front = 0, rear = 0;
    queue[rear++] = start;
    distance[start] = 0;

    while (front < rear)
    {
        int current = queue[front++];
        for (int i = 0; i < adjacencyCount[current]; i++)
        {
            int e = adjacency[current][i];
            int next = edgeTo[e];
            if (distance[next] == -1)
            {
                distance[next] = distance[current] + 1;
                parent[next] = current;
                parentFlight[next] = edgeFlightID[e];
                queue[rear++] = next;
            }
        }
    }

    if (distance[finish] == -1)
    {
        cout << "No route found.\n";
        return;
    }

    int path[100];
    int count = 0;
    int current = finish;
    while (current != -1)
    {
        path[count++] = current;
        current = parent[current];
    }

    int totalFare = 0;
    cout << "\nFewest-leg route:\n";
    for (int i = count - 1; i >= 0; i--)
    {
        cout << airports[path[i]];
        if (i > 0)
        {
            int next = path[i - 1];
            int id = parentFlight[next];
            Node* f = searchFlight(root, id);
            cout << " -- Flight " << id << " --> ";
            if (f != NULL)
                totalFare += f->data.price;
        }
    }
    cout << "\nNumber of legs: " << distance[finish]
        << "\nTotal fare: PKR " << totalFare << "\n";
}

int routeAirports[5];
int routeFlights[4];
int bestAirports[5];
int bestFlights[4];
int routesFound = 0;
int bestFare = 0;
int bestLegs = 0;

void searchAllRoutes(int current, int finish, int legs, int fare)
{
    if (current == finish)
    {
        routesFound++;
        cout << "\nRoute " << routesFound << ": ";
        for (int i = 0; i <= legs; i++)
        {
            cout << airports[routeAirports[i]];
            if (i < legs)
                cout << " -- Flight " << routeFlights[i] << " --> ";
        }
        cout << "\nLegs: " << legs << " | Fare: PKR " << fare << "\n";

        if (routesFound == 1 || fare < bestFare)
        {
            bestFare = fare;
            bestLegs = legs;
            for (int i = 0; i <= legs; i++)
                bestAirports[i] = routeAirports[i];
            for (int i = 0; i < legs; i++)
                bestFlights[i] = routeFlights[i];
        }
        return;
    }

    if (legs >= 4)
        return;

    for (int i = 0; i < adjacencyCount[current]; i++)
    {
        int e = adjacency[current][i];
        int next = edgeTo[e];
        int used = 0;

        for (int j = 0; j <= legs; j++)
            if (routeAirports[j] == next)
                used = 1;

        if (!used)
        {
            Node* f = searchFlight(root, edgeFlightID[e]);
            if (f != NULL)
            {
                routeFlights[legs] = edgeFlightID[e];
                routeAirports[legs + 1] = next;
                searchAllRoutes(next, finish, legs + 1,
                    fare + f->data.price);
            }
        }
    }
}

void allRoutes()
{
    char source[30], destination[30];
    cout << "Enter source airport: ";
    cin >> source;
    cout << "Enter destination airport: ";
    cin >> destination;

    int start = findAirport(source);
    int finish = findAirport(destination);
    if (start == -1 || finish == -1)
    {
        cout << "Airport not found.\n";
        return;
    }

    routesFound = 0;
    bestFare = 0;
    routeAirports[0] = start;
    searchAllRoutes(start, finish, 0, 0);

    if (routesFound == 0)
    {
        cout << "No route found.\n";
        return;
    }

    cout << "\n*** LOWEST-FARE ROUTE ***\n";
    for (int i = 0; i <= bestLegs; i++)
    {
        cout << airports[bestAirports[i]];
        if (i < bestLegs)
            cout << " -- Flight " << bestFlights[i] << " --> ";
    }
    cout << "\nLegs: " << bestLegs
        << " | Lowest fare: PKR " << bestFare << "\n";
}

// -------------------- CONTROLLER OPERATIONS --------------------

void cancelFlight(Heap& h)
{
    int id;
    cout << "Enter Flight ID to cancel: ";
    cin >> id;

    if (searchFlight(root, id) == NULL)
    {
        cout << "Flight not found.\n";
        return;
    }

    removeFromHeap(h, id);
    root = deleteFlight(root, id);
    cout << "Flight cancelled. Removed from BST, heap and graph.\n";
}

void addNewFlight()
{
    Flight f = inputFlight();

    if (searchFlight(root, f.id) != NULL)
    {
        cout << "Duplicate Flight ID rejected.\n";
        return;
    }

    root = insertFlight(root, f);
    cout << "Flight added to BST. Use option 9 to register it in the runway queue.\n";
}

void loadFilesAgain(Heap& h)
{
    // Existing records are not duplicated. Existing heap entries remain.
    loadBST();
    loadHeap(h);
    buildGraph(h);
}

// -------------------- MAIN MENU --------------------

int main()
{
    Heap h;
    h.size = 0;

    loadBST();
    loadHeap(h);
    buildGraph(h);

    int choice = -1;
    int id;

    do
    {
        cout << "\n============================================\n";
        cout << "          FLIGHT MANAGEMENT SYSTEM\n";
        cout << "============================================\n";
       
        cout << "1. Add New Flight\n";
        cout << "2. Search Flight by ID\n";
        cout << "3. Delete Flight by ID\n";
        cout << "4. Display All Flights (Ascending ID)\n";
        cout << "5. Calculate Flight Duration and ETA\n";
        cout << "6. Surprise Feature - Search Flights by Airline\n";
       
      
        cout << "9. Register Flight in Runway Queue\n";
        cout << "10. View Next Flight\n";
        cout << "11. Clear Flight for Takeoff\n";
        cout << "12. Declare Emergency\n";
        cout << "13. Report Flight Delay\n";
        cout << "14. Display Departure Board\n";
       
        cout << "15. Display Airport Network\n";
        cout << "16. Reachable Airports (BFS)\n";
        cout << "17. Fewest-Leg Route (BFS)\n";
        cout << "18. Find All Routes (DFS)\n";
        cout << "\n19. Cancel Flights\n";
        cout << "20. Save Both Files\n";
        cout << "0. Save and Exit\n";
        cout << "============================================\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1)
        {
            addNewFlight();
        }
        else if (choice == 2)
        {
            cout << "Enter Flight ID: ";
            cin >> id;
            Node* f = searchFlight(root, id);
            if (f == NULL)
                cout << "Flight not found.\n";
            else
                showFlight(f->data);
        }
        else if (choice == 3)
        {
            cout << "Enter Flight ID to delete: ";
            cin >> id;
            if (searchFlight(root, id) == NULL)
                cout << "Flight not found.\n";
            else
            {
                removeFromHeap(h, id);
                root = deleteFlight(root, id);
                buildGraph(h);
                cout << "Flight deleted from BST and heap.\n";
            }
        }
        else if (choice == 4)
        {
            if (root == NULL)
                cout << "No flights in database.\n";
            else
                displayFlights(root);
        }
        else if (choice == 5)
        {
            if (root == NULL)
                cout << "No flights in database.\n";
            else
                showETA(root);
        }
        else if (choice == 6)
        {
            char airline[30];
            cout << "Enter Airline Name: ";
            cin >> airline;
            searchByAirline(root, airline);
        }
        else if (choice == 7 || choice == 20)
        {
            saveFiles(root, h);
        }
        else if (choice == 8)
        {
            loadFilesAgain(h);
        }
        else if (choice == 9)
        {
            registerFlight(root, h);
            buildGraph(h);
        }
        else if (choice == 10)
        {
            viewNextFlight(h);
        }
        else if (choice == 11)
        {
            clearNextFlight(h);
            buildGraph(h);
        }
        else if (choice == 12)
        {
            declareEmergency(root, h);
        }
        else if (choice == 13)
        {
            reportDelay(root, h);
        }
        else if (choice == 14)
        {
            displayBoard(h);
        }
        else if (choice == 15)
        {
            buildGraph(h);
            displayNetwork();
        }
        else if (choice == 16)
        {
            buildGraph(h);
            reachableAirports();
        }
        else if (choice == 17)
        {
            buildGraph(h);
            fewestLegRoute();
        }
        else if (choice == 18)
        {
            buildGraph(h);
            allRoutes();
        }
        else if (choice == 19)
        {
            cancelFlight(h);
            buildGraph(h);
        }
        else if (choice == 0)
        {
            saveFiles(root, h);
            cout << "Program ended. Goodbye!\n";
        }
        else
        {
            cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 0);

    return 0;
}
