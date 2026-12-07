
#include <iostream>
#include <fstream>
#include <sstream> // allows us to separate the comma-separated values
#include <string>
using namespace std;
struct Flight {
    int flightID;
    string source;
    string destination;
    string airline;
    string departureTime;
    double duration;
    double price;
    string status;
    int delayMinutes;
    int priorityScore;
};
bool RemoveFlightFromHeap(Flight A[], int &heapSize, int flightID);
void SaveFlights(Flight A[], int heapSize);
struct Node : public Flight {
    Node* left;
    Node* right;
    Node* p;
    bool active;

    Node(int value, string s, string d, string a,
         string dep, double dur, double pr) {

        flightID = value;
        source = s;
        destination = d;
        airline = a;
        departureTime = dep;
        duration = dur;
        price = pr;

        status = "Scheduled";
        delayMinutes = 0;
        priorityScore = 100;

        left = nullptr;
        right = nullptr;
        p = nullptr;
        active = true;
    }
};

void SyncBSTToHeap(Flight A[], int heapSize, Node* record);
int CalculatePriority(string status, int delayMinutes);

class BST {
public:

    string toLower(string text) {  // modified to allow case-insensitive comparison for airline performance summary
        for (int i = 0; i < text.length(); i++) {
            if (text[i] >= 'A' && text[i] <= 'Z') {
                text[i] = text[i] + 32;
            }
        }
        return text;
    }

    Node* root;

    BST() {
        root = nullptr;
    }

    void insert(int key, string s, string d, string a, string dep, double dur, double pr) {
        Node* z = new Node(key, s, d, a, dep, dur, pr);
        Node* y = nullptr;
        Node* x = root;

        while (x != nullptr) {
            y = x;

            if (z->flightID == x->flightID) {
                cout << "Duplicate Flight ID. Insertion failed.\n";
                delete z; // Free the allocated memory for the duplicate node
                return;
            }

            if (z->flightID < x->flightID)
                x = x->left;
            else
                x = x->right;
        }

        z->p = y;

        if (y == nullptr)
            root = z;
        else if (z->flightID < y->flightID)
            y->left = z;
        else
            y->right = z;
    }

    Node* search(int key) {
        Node* x = root;

        while (x != nullptr && x->flightID != key) {
            if (key < x->flightID)
                x = x->left;
            else
                x = x->right;
        }

        return x;
    }

    Node* minimum(Node* x) {
        while (x->left != nullptr) {
            x = x->left;
        }

        return x;
    }
    // update the table only show neccessary info and comment out
    void inorder(Node* x) { // change here to calculate eta remove arrival
        if (x != nullptr) {
            inorder(x->left);
            
            cout << "\nFlight ID: " << x->flightID << endl;
            cout << "Route: " << x->source << " -> " << x->destination << endl;
            cout << "Airline: " << x->airline << endl;
            cout << "Departure: " << x->departureTime << endl;
            cout << "Duration: " << x->duration << " hours" << endl;

            cout << "Price: Rs. " << x->price << endl;

            
            CalculateETA(x->departureTime, x->duration); // calculate eta for each flight
            cout << endl;
            cout << "Status: " << x->status << endl;
            cout << "-------------------------------------" << endl;
            inorder(x->right);
        }
    }

    void transplant(Node* u, Node* v) { // replaces one subtree as a child of its parent with another subtree
        if (u->p == nullptr)
            root = v;
        else if (u == u->p->left)
            u->p->left = v;
        else
            u->p->right = v;

        if (v != nullptr)
            v->p = u->p;
    }

    void deleteNode(int key) { // deletes the node 
        Node* z = search(key);

        if (z == nullptr) {
            cout << "Flight ID not found.\n";
            return;
        }

        // CASE 1: z has no left child
        if (z->left == nullptr) {
            transplant(z, z->right);
        }

        // CASE 2: z has a left child but no right child
        else if (z->right == nullptr) {
            transplant(z, z->left);
        }

        // CASE 3 and CASE 4: z has two children
        else {
            Node* y = minimum(z->right);

            // CASE 3: successor is z's direct right child
            if (y->p == z) {
                transplant(z, y); // 

                y->left = z->left; // replacing and updating pointers
                y->left->p = y;
            }

            // CASE 4: successor is deeper in right subtree
            else {
                transplant(y, y->right);

                y->right = z->right;
                y->right->p = y;

                transplant(z, y);

                y->left = z->left;
                y->left->p = y;
            }
        }

        delete z;
    }
    // expected time of arrival calculation 
    int tominutes(string time) {
        int hours = stoi(time.substr(0, 2)); // stoi converted string to int
        int minutes = stoi(time.substr(3, 2)); // substr extracts a substring from the string, starting at index 3 and of length 2
        return hours * 60 + minutes;
    }
    int CalculateETA(string dep, double dur) {
        int depMinutes = tominutes(dep);
        int durMinutes = dur * 60; // convert duration in hours to minutes
        int totalminutes = depMinutes + durMinutes;
        int totalhours = (totalminutes % 1440) / 60; // 1440 = 24 * 60 (minutes in a day)
        int remainingminutes = totalminutes % 60;
        cout << "ETA: ";
        if (totalminutes >= 1440) {
            cout << "Next day ";
        }
        cout << totalhours << ":";
        if (remainingminutes < 10) {
            cout << "0"; // e.g 12:05 instead of 12:5
        }

        cout << remainingminutes << "\t";
        return totalminutes;

    }    
    void display() {
        cout << "\n================= FLIGHT RECORDS ==================\n";
        
        inorder(root);
    }

    // no in order otherwise skewed
    void savePreorder(Node* x, ofstream& file) {
        if (x != nullptr) {
            

            file << x->flightID << "," << x->source << "," << x->destination << "," << x->airline << ","
                << x->departureTime << "," << x->duration << "," << x->price << "," << x->status << "," 
                << x->active << "," << x->delayMinutes << ","  << x->priorityScore << endl;

            savePreorder(x->left, file);
            savePreorder(x->right, file);

        }
    }

    
    void saveFlights() {
        ofstream file("flights.txt");

        if (!file) {
            cout << "Error opening file.\n";
            return;
        }

        savePreorder(root, file);

        file.close();

        cout << "Flights saved successfully.\n";
    }

    
    void loadFlights(BST& activeTree) {
        ifstream file("flights.txt"); // opens the file in read mode

        if (!file) {
            cout << "No saved file found. Starting with an empty BST.\n";
            return;
        }

        string line;

        while (getline(file, line)) { // reads one complete line from the file and stores it in the string variable 'line'
            
            if (line.empty()) {
                continue;
            }
            stringstream ss(line); // allows us to separate the comma-separated values in the line

            string id, s, d, a, dep;
            string dur, pr, stat, activevalue;
            string delay, score;

            getline(ss, id, ','); // reads the first value (flightID) from the stringstream and stores it in the string variable 'id'
            getline(ss, s, ',');
            getline(ss, d, ',');
            getline(ss, a, ',');
            getline(ss, dep, ',');
            getline(ss, dur, ',');
            getline(ss, pr, ',');
            getline(ss, stat, ',');
            getline(ss, activevalue, ',');
            getline(ss, delay, ',');
            getline(ss, score);

            try{
                int flightID = stoi(id); // converts Flight ID to integer
                double duration = stod(dur); // converts Duration to double
                double price = stod(pr);
                bool isActive = ( activevalue.empty() ||activevalue == "1"); // converts active value to boolean

                int delayMinutes = 0;
                if (!delay.empty())
                    delayMinutes = stoi(delay);
                
                if (delayMinutes < 0 || delayMinutes > 99){
                    continue;
                } 
                if (stat == "Scheduled" || stat == "Early"){
                    delayMinutes = 0;
                } 
                if (stat == "Cancelled"){
                    isActive = false;
                } 
                int priorityScore = CalculatePriority(stat, delayMinutes); // if status was manually changed then priority score updates 

                // Prevent duplicate IDs
                if (search(flightID) == nullptr) { // checks whethe rthe ID already exists
                    insert(flightID, s, d, a, dep, duration, price); // inserts the flight into the BST if the ID does not already exist
                    
                    Node* historyFlight = search(flightID); // searches for the flight in the history tree to update its status and active status
                    historyFlight->status = stat; // update the status in the history tree
                    historyFlight->active = isActive; // update the active status in the history tree
                    historyFlight->delayMinutes = delayMinutes;
                    historyFlight->priorityScore = priorityScore;

                    if (isActive){
                        activeTree.insert(flightID, s, d, a, dep, duration, price); // insert into the active BST only if the flight is active
                        Node* activeFlight = activeTree.search(flightID);
                        activeFlight->status = stat; // update the status in the active tree
                        activeFlight->delayMinutes = delayMinutes;
                        activeFlight->priorityScore = priorityScore;
                    }
                }
            }
            catch(...){
                cout << "Invalid flight record skipped. \n";
            }
        }

        file.close();

        cout << "Flights loaded successfully.\n";
    }
    // special feature to calculate the performance of a specific airline based on the number of flights that are scheduled, delayed, or cancelled
    void airlinePerformance(Node* x, string name, int& total, int& scheduled, int& delayed, int& cancelled, int& early, int& emergency) {
        // recursive inorder traversal                         
        if (x != nullptr) {

            airlinePerformance(x->left, name, total, scheduled, delayed, cancelled, early, emergency);

            if (toLower(x->airline) == toLower(name)) {

                total++;

                if (toLower(x->status) == toLower("Scheduled") || toLower(x->status) == toLower("S")) {
                    scheduled++;
                }
                else if (toLower(x->status) == toLower("Delayed") || toLower(x->status) == toLower("D")) {
                    delayed++;
                }
                else if (toLower(x->status) == toLower("Cancelled") || toLower(x->status) == toLower("C")) {
                    cancelled++;
                }
                else if ( toLower(x->status) == toLower("Early") || toLower(x->status) == toLower("E")) {
                    early++;
                }
                else if (toLower(x->status) == "emergency")
                {
                    emergency++;
                }
            }

            airlinePerformance(x->right, name, total, scheduled, delayed, cancelled, early, emergency);
        }
    }

    
    void displayAirlinePerformance(string name) {

        int total = 0;
        int scheduled = 0;
        int delayed = 0;
        int cancelled = 0;
        int early = 0;
        int emergency = 0;

        airlinePerformance(root, name, total, scheduled, delayed, cancelled, early, emergency);

        if (total == 0) {
            cout << "No flights found for this airline.\n";
            return;
        }

        cout << "\n========== AIRLINE PERFORMANCE SUMMARY ==========\n";

        cout << "Airline: " << name << "\n";
        cout << "Total Flights: " << total << "\n";
        cout << "Scheduled Flights: " << scheduled << "\n";
        cout << "Delayed Flights: " << delayed << "\n";
        cout << "Cancelled Flights: " << cancelled << "\n";
        cout << "Early Flights: " << early << endl;
        cout << "Emergency Flights: " << emergency << endl;

        cout << "=================================================\n";
    }



};

void FlightDatabaseMenu(BST &tree, BST &historyTree, Flight A[], int &heapSize) {
    int choice, key;
    string source, destination, airline, dep;
    double dur, pr;
    string stat;


    do{
        cout << "\n===== Flight Management System =====\n";
        cout<<"1. Add new flight.\n";
        cout<<"2. Delete a flight by ID\n";
        cout<<"3. Search for a flight by ID\n";
        cout<<"4. Display all Flights (Ascending Flight ID)\n";
        cout<<"5. Update Flight Status\n"; // change to update flight status to early/cancelled/delayed
        cout<<"6. Display Airline Performance Summary (Special Feature)\n";
        cout<<"7. Save Flights to File\n";
        // cout<<"8. Load Flights from File\n";
        cout<<"9. Return to Main Menu\n";
        cout<<"\n=====================================\n";
        cout<<"Enter choice: ";
        cin>>choice;
        
        switch(choice){
            case 1:
                cout<<"Enter a unique flight ID to insert: "; // use search to check if flight ID already exists
                cin>>key;
                if (historyTree.search(key) != nullptr) {
                    cout << "Flight ID already exists. Please enter a unique flight ID.\n";
                    break;
                }
                cout<< "Enter source: ";
                cin>> source;
                cout<< "Enter destination: ";
                cin>> destination;
                cout<< "Enter airline: "; 
                cin>> airline;
                cout<< "Enter departure: ";
                cin>> dep;
                
                cout<< "Enter duration: ";
                cin>> dur;
                cout<< "Enter price: ";
                cin>> pr;
                
                historyTree.insert(key, source, destination, airline, dep, dur, pr);

                
                tree.insert(key, source, destination, airline, dep, dur, pr);
                
                break;
            case 2:
                if (tree.root == nullptr) {
                    cout << "Record is empty. Cannot delete.\n";
                    break;
                }
                cout<<"Enter Flight ID to delete: ";
                cin>>key;
                if (tree.search(key) != nullptr) {
                    Node* historyFlight = historyTree.search(key);

                    if (historyFlight != nullptr) {
                        historyFlight->active = false; // mark the flight as inactive in the history tree manually deleted
                    }
                    RemoveFlightFromHeap(A, heapSize, key);
                    tree.deleteNode(key); // delete the flight from the active BST
                    cout << "Flight deleted successfully.\n";
                }
                else {
                    cout << "Flight ID not found.\n";
                }
                break;
            case 3:
            {
                if (tree.root == nullptr) {
                    cout << "Record is empty. Cannot search.\n";
                    break;
                }
                cout<<"Enter Flight ID to search: ";
                cin>>key;
                Node * flight = tree.search(key);
                if(flight != nullptr){
                    cout<<"Flight found.\n";
                    cout << "Source: " << flight->source << endl;
                    cout << "Destination: " << flight->destination << endl;
                    cout << "Airline: " << flight->airline << endl;
                    cout << "Departure: " << flight->departureTime << endl;
                    cout << "Duration: " << flight->duration << endl;
                    cout << "Status: " << flight->status << endl;
                    cout << "Price: Rs. " << flight->price << endl;
                    cout << "Delay Minutes: " << flight->delayMinutes << endl;
                    cout << "Priority Score: "  << flight->priorityScore << endl;
                    tree.CalculateETA(flight->departureTime, flight->duration);
                }
                else{
                    cout<<"Flight not found.\n";
                } 
                break;
            }
            case 4:
                if (tree.root == nullptr) {
                    cout << "Record is empty. Nothing to display.\n";
                    break;
                }
                tree.display();
                break;
            case 5:
            {
                if (tree.root == nullptr) {
                    cout << "No active flights available. to update.\n";
                    break;
                }
                cout<<"Enter Flight ID to update status: ";
                cin>>key;

                Node* flight = tree.search(key);
                Node* historyFlight = historyTree.search(key); // search for the flight in the history tree to check if it exists
                if (flight == nullptr) {
                    cout<<"Active Flight not found.\n";
                    break;
                }
                if (historyFlight == nullptr) {
                    cout << "Flight history record not found.\n";
                    break;
                }
                
                int statusChoice;
                cout<<"\nSelect new flight status:\n";
                cout << "1. Early\n";
                cout << "2. Delayed\n";
                cout << "3. Cancelled\n";
                cin >> statusChoice;
                if (flight->status == "Emergency" && statusChoice != 3)
                {
                    cout << "Emergency flight cannot be downgraded!"
                        << endl;
                    break;
                }
                if (statusChoice == 1 || statusChoice == 2)
                {
                    string newDeparture;
                    int delay = 0;

                    cout << "Enter new departure time (HH:MM): ";
                    cin >> newDeparture;

                    if (statusChoice == 2)
                    {
                        cout << "Enter total delay minutes (0-99): ";
                        cin >> delay;

                        if (delay < 0 || delay > 99)
                        {
                            cout << "Invalid delay minutes!" << endl;
                            break;
                        }
                    }

                    if (statusChoice == 1)
                    {
                        flight->status = "Early";
                    }
                    else
                    {
                        flight->status = "Delayed";
                    }

                    flight->departureTime = newDeparture;
                    flight->delayMinutes = delay;

                    flight->priorityScore = CalculatePriority(flight->status, flight->delayMinutes);

                    // Update history record
                    historyFlight->status = flight->status;
                    historyFlight->departureTime = flight->departureTime;
                    historyFlight->delayMinutes = flight->delayMinutes;
                    historyFlight->priorityScore = flight->priorityScore;

                    // Synchronize heap
                    SyncBSTToHeap(A, heapSize, flight);

                    cout << "Flight status updated successfully!" << endl;
                    cout << "New status: " << flight->status << endl;
                    cout << "New departure: " << flight->departureTime << endl;

                    tree.CalculateETA(flight->departureTime, flight->duration);
                }
                else if (statusChoice == 3) {
                    historyFlight->status = "Cancelled"; // retain the flight in the history tree with status Cancelled
                    historyFlight->active = false;
                    RemoveFlightFromHeap(A, heapSize, key);
                    tree.deleteNode(key); // remove the flight from the active BST
                    cout << "Flight status updated to Cancelled, removed from active BST and retained in history BST.\n";
                } else {
                    cout << "Invalid choice. Flight status not updated.\n";
                }
                break;
            }
            case 6:
                if (historyTree.root == nullptr) {
                    cout << "Record is empty. Cannot display performance summary.\n";
                    break;
                }
                cout<<"Enter Airline name to display performance summary: ";
                cin>>airline;
                historyTree.displayAirlinePerformance(airline);
                break;    
            case 7:
                historyTree.saveFlights();
                SaveFlights(A, heapSize);
                break;
            
            case 9:
                historyTree.saveFlights(); // Save flights before exiting
                cout<<"Returning to Main menu...\n";
                break;
            default:
                cout<<"Invalid choice. Try again.\n";
        }

    } while (choice != 9);

    
}








// MODULE 2






const int MAX_FLIGHTS = 100;


bool HigherPriority(Flight A, Flight B)
{
    // Rule 1: Higher priority score comes first
    if (A.priorityScore != B.priorityScore)
    {
        return A.priorityScore > B.priorityScore;
    }

    // Rule 2: Earlier departure time comes first
    if (A.departureTime != B.departureTime)
    {
        return A.departureTime < B.departureTime;
    }

    // Rule 3: Lower Flight ID comes first
    return A.flightID < B.flightID;
}

// A[1] to A[n] contain the emergency scores.
// Index 0 is intentionally not used.

void Heapify(Flight A[], int i, int heapSize) // i is index where vioaltion occured and top down procedure
{
    // TODO 1
    int L = 2 * i;
    int R = 2 * i + 1;

    // TODO 2
    int largest = i;

    // TODO 3
    if (L <= heapSize && HigherPriority(A[L], A[largest]))
    {
        largest = L;
    }

    // TODO 4
    if (R <= heapSize && HigherPriority(A[R], A[largest]))
    {
        largest = R;
    }

    // TODO 5
    if (largest != i)
    {
        Flight temp = A[i];
        A[i] = A[largest];
        A[largest] = temp;
        Heapify(A, largest, heapSize);
    }
}

void BuildHeap(Flight A[], int n, int &heapSize) // botton up procedure
{
    // TODO 6
    heapSize = n;

    // TODO 7
    for (int i = n / 2; i >= 1; i--)
    {
        Heapify(A, i, heapSize);
    }
}

// void HeapSort(int A[], int n)
// {
//     int heapSize;

//     // TODO 8
//     BuildHeap(A, n, heapSize);

//     // TODO 9
//     for (int i = n; i >= 2; i--)
//     {
//         int temp = A[1];
//         A[1] = A[i];
//         A[i] = temp;
//         heapSize--;
//         Heapify(A, 1, heapSize);
//     }
// }

// priority heaps
// Flight HeapMax(Flight A[], int heapSize)
// {
//     return A[1];
// }
Flight HeapExtractMax(Flight A[], int &heapSize)
{
    if (heapSize < 1)
    {
        cout << "Heap underflow" << endl;
        return Flight();  // returns a default Flight object if the heap is empty
    }

    Flight maxflight = A[1];
    A[1] = A[heapSize];
    heapSize--;
    if (heapSize >= 1) {
        Heapify(A, 1, heapSize);
    }
    
    return maxflight;
}
void HeapIncreaseKey(Flight A[], int i, Flight newflight) // to declare emergency
{
    if (newflight.priorityScore < A[i].priorityScore)
    {
        cout << "New priority score is smaller than current" << endl;
        return; 
    }

    A[i] = newflight; // updates the flight (higher priority)
    while (i > 1 && HigherPriority(A[i], A[i/2])) // checks whether updated flight has higher prirotiy than its parent 
    {
        Flight temp = A[i]; // moves up so we can't call heapify on the parent because it will break the heap property
        A[i] = A[i / 2];
        A[i / 2] = temp;
        i = i / 2;
    }
}
// whether an updated flight should move upwards or downwards
void HeapUpdateKey(Flight A[], int i, int heapSize, Flight updatedFlight)
{
    if (HigherPriority(updatedFlight, A[i]))
    {
        HeapIncreaseKey(A, i, updatedFlight); // move upward if higher priority
    }
    else
    {
        A[i] = updatedFlight;
        Heapify(A, i, heapSize); // otherwise move downwards
    }
}
// inserts at end with -1 priority
void MaxHeapInsert(Flight A[], int &heapSize, Flight newflight)
{
    if (heapSize >= MAX_FLIGHTS)
    {
        cout << "Runway queue is full!" << endl;
        return;
    }
    heapSize++;

    A[heapSize] = newflight; 
    A[heapSize].priorityScore = -1; // set to a very low priority score
    HeapIncreaseKey(A, heapSize, newflight); // update the flight with the correct priority score and maintain the heap property
    
}

int SearchFlight(Flight A[], int heapSize, int flightID)
{
    for (int i = 1; i <= heapSize; i++)
    {
        if (A[i].flightID == flightID)
        {
            return i;
        }
    }

    return -1;
}
// specific flight removal cuz of bst 
bool RemoveFlightFromHeap(Flight A[], int &heapSize, int flightID)
{
    int index = SearchFlight(A, heapSize, flightID);

    if (index == -1)
    {
        return false;
    }

    // Replace selected flight with last flight
    A[index] = A[heapSize]; // to maintain complete binary tree structure

    heapSize--;

    // Restore heap property
    if (index <= heapSize) // check to ensure index is still within the bounds of the heap after decrementing heapSize
    {
        if (index > 1 && HigherPriority(A[index], A[index / 2]))
        {
            HeapIncreaseKey(A, index, A[index]);
        }
        else
        {
            Heapify(A, index, heapSize);
        }
    }

    return true;
}
int CalculatePriority(string status, int delayMinutes)
{
    int baseScore;
    if (status == "Emergency")
    {
        baseScore = 300;
    }
    else if (status == "Delayed")
    {
        baseScore = 200;
    }
    else
    {
        baseScore = 100; // Scheduled
    }
    return baseScore + delayMinutes; // Add delay minutes to the base score
}

// declaring emergency in heap does not reflect in bst so to counter that
void SyncFlightToBST(Flight F, BST &tree, BST &historyTree)
{
    Node* record = tree.search(F.flightID); // pointer to the node in the BST
    Node* historyRecord = historyTree.search(F.flightID); // pointer to node in history bst

    if (record != nullptr)
    {
        record->status = F.status;
        record->delayMinutes = F.delayMinutes;
        record->priorityScore = F.priorityScore;
    }

    if (historyRecord != nullptr)
    {
        historyRecord->status = F.status;
        historyRecord->delayMinutes = F.delayMinutes;
        historyRecord->priorityScore = F.priorityScore;
    }
}
// changes in bst to be reflected in heap
void SyncBSTToHeap(Flight A[], int heapSize, Node* record)
{
    int index = SearchFlight(A, heapSize, record->flightID);

    if (index == -1)
    {
        return;
    }

    Flight updatedFlight = *record; // copies flight portion of the node (object slicing)
    if (updatedFlight.status == "Early")
    {
        updatedFlight.status = "Scheduled";
        updatedFlight.delayMinutes = 0;
        updatedFlight.priorityScore = 100;
    }
    HeapUpdateKey(A, index, heapSize, updatedFlight); 
}
void RegisterFlight(Flight A[], int &heapSize, BST &tree, BST &historyTree)
{
    if (heapSize >= MAX_FLIGHTS)
    {
        cout << "Runway queue is full!" << endl;
        return;
    }

    int flightID;

    cout << "Enter Flight ID: ";
    cin >> flightID;

    // Check if flight is already in heap
    if (SearchFlight(A, heapSize, flightID) != -1)
    {
        cout << "Flight already exists in runway queue!" << endl;
        return;
    }

    // Search for flight in BST
    Node* record = tree.search(flightID); // record is a pointer to the node in the BST

    if (record == nullptr)
    {
        cout << "Flight does not exist in BST database!" << endl;
        return;
    }

    // Only Scheduled or Delayed flights can register
    if (record->status != "Scheduled" && record->status != "Delayed")
    {
        cout << "Flight is not eligible for registration!" << endl;
        return;
    }

    // Copy flight details from BST
    Flight F = *record;  // copies flught portion of the node (object slicing)

    if (F.status == "Scheduled")
    {
        F.delayMinutes = 0;
    }
    else if (F.status == "Delayed")
    {
        cout << "Current delay: " << F.delayMinutes << " minutes" << endl;
    }
    // calculate score again to ensure it is up to date with the current status and delay
    F.priorityScore = CalculatePriority( F.status, F.delayMinutes);

    MaxHeapInsert(A, heapSize, F);
    SyncFlightToBST(F, tree, historyTree); // update the BST with the new priority score and status

    cout << "Flight registered successfully!" << endl;
    cout << "Flight ID: " << F.flightID << endl;
    cout << "Route: " << F.source << " -> " << F.destination << endl;
    cout << "Priority Score: " << F.priorityScore << endl;
}
// peek

void ViewNextFlight(Flight A[], int heapSize)
{
    if (heapSize == 0)
    {
        cout << "No flights in the queue." << endl;
        return;
    }

    cout << "\n===== Next Flight =====" << endl;

    cout << "Flight ID: " << A[1].flightID << endl;
    cout << "Source: " << A[1].source << endl;
    cout << "Destination: " << A[1].destination << endl;
    cout << "Airline: " << A[1].airline << endl;
    cout << "Departure Time: " << A[1].departureTime << endl;
    cout << "Duration: " << A[1].duration << endl;
    cout << "Price: " << A[1].price << endl;
    cout << "Status: " << A[1].status << endl;
    cout << "Delay Minutes: " << A[1].delayMinutes << endl;
    cout << "Priority Score: " << A[1].priorityScore << endl;
}
// remove max priority flight from the heap
void ClearFlightforTakeoff(Flight A[], int &heapSize)
{
    if (heapSize == 0)
    {
        cout << "No flights in the queue." << endl;
        return;
    }

    // Remove the highest-priority flight
    Flight F = HeapExtractMax(A, heapSize);

    cout << "\n===== Flight Cleared for Takeoff =====" << endl;

    cout << "Flight ID: " << F.flightID << endl;
    cout << "Airline: " << F.airline << endl;
    cout << "Source: " << F.source << endl;
    cout << "Destination: " << F.destination << endl;
    cout << "Departure Time: " << F.departureTime << endl;
    cout << "Status: " << F.status << endl;
    cout << "Priority Score: " << F.priorityScore << endl;

    cout << "\nFlight cleared successfully!" << endl;
    cout << "Flight record retained in BST database." << endl;
}

void DeclareEmergency(Flight A[], int heapSize, BST &tree, BST &historyTree){
    int flightID;
    cout << "Enter Flight ID to declare emergency: ";
    cin >> flightID;

    int index = SearchFlight(A, heapSize, flightID);
    if (index == -1)
    {
        cout << "Flight ID not found!" << endl;
        return;
    }
    if (A[index].status == "Emergency")
    {
        cout << "Flight is already declared as emergency!" << endl;
        return;
    }
    Flight updatedFlight = A[index]; // heapincreasekey called later wrong synchonisation may take place if we dont use a copy
    updatedFlight.status = "Emergency";
    updatedFlight.priorityScore = CalculatePriority(updatedFlight.status, updatedFlight.delayMinutes);
    HeapIncreaseKey(A, index, updatedFlight);
    SyncFlightToBST(updatedFlight, tree, historyTree);

    cout << "Emergency declared for Flight ID: " << updatedFlight.flightID << endl;
}
void ReportFlightDelay(Flight A[], int heapSize, BST &tree, BST &historyTree)
{
    int flightID;
    int newDelay; // increase/decrease

    cout << "Enter Flight ID to report delay: ";
    cin >> flightID;

    int index = SearchFlight(A, heapSize, flightID);

    if (index == -1)
    {
        cout << "Flight not found in runway queue!" << endl;
        return;
    }

    cout << "Current delay: " << A[index].delayMinutes << " minutes" << endl;

    cout << "Enter updated total delay (0-99): ";
    cin >> newDelay;

    if (newDelay < 0 || newDelay > 99)
    {
        cout << "Invalid delay minutes!" << endl;
        return;
    }

    Flight updatedFlight = A[index];

    updatedFlight.delayMinutes = newDelay; // replaces existing delay

    // Emergency status must never be downgraded
    if (updatedFlight.status != "Emergency")
    {
        if (newDelay == 0)
        {
            updatedFlight.status = "Scheduled";
        }
        else
        {
            updatedFlight.status = "Delayed";
        }
    }

    // Recalculate priority
    updatedFlight.priorityScore = CalculatePriority(updatedFlight.status, updatedFlight.delayMinutes);

    // Restore heap property
    HeapUpdateKey(A, index, heapSize, updatedFlight);

    // Synchronize both BSTs
    SyncFlightToBST(updatedFlight, tree, historyTree);

    cout << "\nFlight delay updated successfully!" << endl;
    cout << "New Status: " << updatedFlight.status << endl;
    cout << "Total Delay: " << updatedFlight.delayMinutes << endl;
    cout << "New Priority Score: " << updatedFlight.priorityScore << endl;
}
void DisplayDepartureBoard(Flight A[], int heapSize){
    if (heapSize == 0){
        cout << "No flights in the queue." << endl;
        return;
    }
    Flight temp[MAX_FLIGHTS + 1];
    for (int i = 1; i <= heapSize; i++){
        temp[i] = A[i]; // create a copy of the heap to avoid modifying the original
    }
    int tempHeapSize = heapSize;
    // we want to display the flights in order of priority without modifying the original heap, so we will extract flights from a copy of the heap
    cout << "\n======= Departure Board =======:" << endl;
    // coloumn
    cout << "Position\tFlight ID\t\tStatus\t\t\tScore \t\tDeparture Time" << endl;
    int position = 1;
    while (tempHeapSize > 0){
        Flight F = HeapExtractMax(temp, tempHeapSize);
        cout << position << "\t\t" << F.flightID << "\t\t\t"  << F.status << "   \t\t" << F.priorityScore << "  1\t\t" << F.departureTime << endl;
        position++;
    }
    cout << "===============================" << endl;
}
void SaveFlights(Flight A[], int heapSize)
{
    ofstream file("priority_flights.txt");

    if (!file) // check if the flight openedusccessfully
    {
        cout << "Error opening file." << endl;
        return;
    }

    for (int i = 1; i <= heapSize; i++)
    {
        file << A[i].flightID << "," << A[i].source << "," << A[i].destination << "," << A[i].airline << "," << A[i].departureTime << ","  << A[i].duration << "," << A[i].price << "," << A[i].status << "," << A[i].delayMinutes << "," << A[i].priorityScore << endl;
    }

    file.close();
    cout << "Flights saved successfully." << endl;
}
void LoadFlights(Flight A[], int &heapSize, BST &tree)
{
    heapSize = 0;

    ifstream file("priority_flights.txt");

    if (!file)
    {
        cout << "No saved runway queue found." << endl;
        return;
    }

    string line;

    while (getline(file, line) && heapSize < MAX_FLIGHTS)
    {
        if (line.empty())
            continue;

        stringstream ss(line); // allows us to separate the comma-separated values in the line
        string id;

        getline(ss, id, ','); // reads the first value (flightID) from the stringstream and stores it in the string variable 'id'

        try
        {
            int flightID = stoi(id);

            // Search master database
            Node* record = tree.search(flightID);

            if (record == nullptr)
                continue;

            // Prevent duplicate flights
            if (SearchFlight(A, heapSize, flightID) != -1)
                continue;

            Flight F = *record; // copies complete flight info 

            // Validate status
            if (F.status != "Scheduled" &&  F.status != "Delayed" && F.status != "Emergency" && F.status != "Early")
            {
                continue;
            }

            if (F.status == "Early")
                F.status = "Scheduled";

            if (F.delayMinutes < 0 || F.delayMinutes > 99)
                continue;

            if (F.status == "Scheduled")
                F.delayMinutes = 0;

            F.priorityScore = CalculatePriority(F.status, F.delayMinutes);

            heapSize++;
            A[heapSize] = F;
        }
        catch (...)
        {
            cout << "Invalid runway record skipped.\n";
        }
    }

    file.close();

    BuildHeap(A, heapSize, heapSize);

    cout << "Runway queue loaded successfully." << endl;
}


void RunwayCommandMenu(Flight A[], int &heapSize, BST &tree, BST &historyTree) {
    int choice;

    do
    {
        cout << "\n========== RUNWAY COMMAND ==========" << endl;
        cout << "1. Register Flight" << endl;
        cout << "2. View Next Flight" << endl;
        cout << "3. Clear Flight for Takeoff" << endl;
        cout << "4. Declare Emergency" << endl;
        cout << "5. Report Flight Delay" << endl;
        cout << "6. Display Departure Board" << endl;
        cout << "0. Return to Main Menu" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                RegisterFlight(A, heapSize, tree, historyTree);
                break;

            case 2:
                ViewNextFlight(A, heapSize);
                break;

            case 3:
                ClearFlightforTakeoff(A, heapSize);
                break;

            case 4:
                DeclareEmergency(A, heapSize, tree, historyTree);
                break;

            case 5:
                ReportFlightDelay(A, heapSize, tree, historyTree);
                break;

            case 6:
                DisplayDepartureBoard(A, heapSize);
                break;

            case 0:
                
                cout << "Returning to main menu!" << endl;
                break;

            default:
                cout << "Invalid choice! Try again." << endl;
        }

    } while (choice != 0);

    
    
}


int main() {
    BST tree;
    BST historyTree;

    Flight A[MAX_FLIGHTS + 1];
    int heapSize = 0;
    // bst file
    historyTree.loadFlights(tree);
    // heap file
    LoadFlights(A, heapSize, tree); // searches in bst before adding in heap

    int choice;

    do {
        cout << "\n===== FLIGHT MANAGEMENT SYSTEM =====\n";
        cout << "1. Flight Database (BST)\n";
        cout << "2. Runway Command (Max-Heap)\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                FlightDatabaseMenu(tree, historyTree, A, heapSize);
                break;

            case 2:
                RunwayCommandMenu(A, heapSize, tree, historyTree);
                break;

            case 0:
                historyTree.saveFlights();
                SaveFlights(A, heapSize);
                cout << "Exiting system...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
