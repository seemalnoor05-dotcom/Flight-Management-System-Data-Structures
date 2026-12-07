
#include <iostream>
#include <fstream>
#include <sstream> // allows us to separate the comma-separated values
using namespace std;

struct Node {
    int key;  // flightID
    Node* left;
    Node* right;
    Node* p;
    string source;
    string destination;
    string airline;
    string departure;
    string arrival;
    double duration;
    double price;
    string status;

    Node(int value, string s, string d, string a, string dep, string arr, double dur, double pr, string stat) {
        key = value;
        left = nullptr;
        right = nullptr;
        p = nullptr;
        source = s;
        destination = d;
        airline = a;
        departure = dep;
        arrival = arr;
        duration = dur;
        price = pr;
        status = stat;       
    }
};

class BST {
public:
    Node* root;

    BST() {
        root = nullptr;
    }

    void insert(int key, string s, string d, string a, string dep, string arr, double dur, double pr, string stat) {
        Node* z = new Node(key, s, d, a, dep, arr, dur, pr, stat);
        Node* y = nullptr;
        Node* x = root;

        while (x != nullptr) {
            y = x;

            if (z->key == x->key) {
                cout << "Duplicate Flight ID. Insertion failed.\n";
                delete z; // Free the allocated memory for the duplicate node
                return;
            }

            if (z->key < x->key)
                x = x->left;
            else
                x = x->right;
        }

        z->p = y;

        if (y == nullptr)
            root = z;
        else if (z->key < y->key)
            y->left = z;
        else
            y->right = z;
    }

    Node* search(int key) {
        Node* x = root;

        while (x != nullptr && x->key != key) {
            if (key < x->key)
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

    void inorder(Node* x) {
        if (x != nullptr) {
            inorder(x->left);
            cout << x->key << " ";
            cout << "Source: " << x->source << ", Destination: " << x->destination << ", Airline: " << x->airline
                 << ", Departure: " << x->departure << ", Arrival: " << x->arrival
                 << ", Duration: " << x->duration << ", Price: " << x->price
                 << ", Status: " << x->status << "\n";
            inorder(x->right);
        }
    }

    void transplant(Node* u, Node* v) {
        if (u->p == nullptr)
            root = v;
        else if (u == u->p->left)
            u->p->left = v;
        else
            u->p->right = v;

        if (v != nullptr)
            v->p = u->p;
    }

    void deleteNode(int key) {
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
                transplant(z, y);

                y->left = z->left;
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
        int totalhours = totalminutes / 60;
        int remainingminutes = totalminutes % 60;
        cout << "Expected Time of Arrival: " << totalhours << ":" << remainingminutes << "\n";
        return totalminutes;

    }


    void display() {
        cout << "Inorder: ";
        inorder(root);
        cout << "\n";
    }

    
    void saveInorder(Node* x, ofstream& file) {
        if (x != nullptr) {
            saveInorder(x->left, file);

            file << x->key << ","
                << x->source << ","
                << x->destination << ","
                << x->airline << ","
                << x->departure << ","
                << x->arrival << ","
                << x->duration << ","
                << x->price << ","
                << x->status << "\n";

            saveInorder(x->right, file);
        }
    }

    
    void saveFlights() {
        ofstream file("flights.txt");

        if (!file) {
            cout << "Error opening file.\n";
            return;
        }

        saveInorder(root, file);

        file.close();

        cout << "Flights saved successfully.\n";
    }

    
    void loadFlights() {
        ifstream file("flights.txt");

        if (!file) {
            cout << "No saved file found. Starting with an empty BST.\n";
            return;
        }

        string line;

        while (getline(file, line)) { // reads one complete line from the file and stores it in the string variable 'line'
            stringstream ss(line); // allows us to separate the comma-separated values in the line

            string id, s, d, a, dep, arr;
            string dur, pr, stat;

            getline(ss, id, ','); // reads the first value (flightID) from the stringstream and stores it in the string variable 'id'
            getline(ss, s, ',');
            getline(ss, d, ',');
            getline(ss, a, ',');
            getline(ss, dep, ',');
            getline(ss, arr, ',');
            getline(ss, dur, ',');
            getline(ss, pr, ',');
            getline(ss, stat);

            int flightID = stoi(id); // converts Flight ID to integer
            double duration = stod(dur); // converts Duration to double
            double price = stod(pr);

            // Prevent duplicate IDs
            if (search(flightID) == nullptr) { // checks whethe rthe ID already exists
                insert(flightID, s, d, a, dep, arr, // inserts the flight into the BST if the ID does not already exist
                    duration, price, stat);
            }
        }

        file.close();

        cout << "Flights loaded successfully.\n";
    }
    // special feature to calculate the performance of a specific airline based on the number of flights that are scheduled, delayed, or cancelled
    void airlinePerformance(Node* x, string name,
                            int& total, int& scheduled,
                            int& delayed, int& cancelled) {

        if (x != nullptr) {

            airlinePerformance(x->left, name, total,
                            scheduled, delayed, cancelled);

            if (x->airline == name) {

                total++;

                if (x->status == "Scheduled") {
                    scheduled++;
                }
                else if (x->status == "Delayed") {
                    delayed++;
                }
                else if (x->status == "Cancelled") {
                    cancelled++;
                }
            }

            airlinePerformance(x->right, name, total,
                            scheduled, delayed, cancelled);
        }
    }

    
    void displayAirlinePerformance(string name) {

        int total = 0;
        int scheduled = 0;
        int delayed = 0;
        int cancelled = 0;

        airlinePerformance(root, name, total,
                        scheduled, delayed, cancelled);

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

        cout << "=================================================\n";
    }



};

int main() {
    BST tree;
    tree.loadFlights();

    int choice, key;
    string source, destination, airline, dep, arr;
    double dur, pr;
    string stat;


    do{
        cout << "===== Flight Management System =====\n";
        cout<<"1. Add new flight.\n";
        cout<<"2. Delete a flight by ID\n";
        cout<<"3. Search for a flight by ID\n";
        cout<<"4. Display all Flights (Ascending Flight ID)\n";
        cout<<"5. Calculate Flight Duration and ETA\n";
        cout<<"6. Display Airline Performance Summary (Special Feature)\n";
        cout<<"7. Save Flights to File\n";
        cout<<"8. Load Flights from File\n";
        cout<<"9. Exit\n";
        cout<<"=====================================\n";
        cout<<"Enter choice: ";
        cin>>choice;
        
        switch(choice){
            case 1:
                cout<<"Enter a unique flight ID to insert: "; // use search to check if flight ID already exists
                cin>>key;
                if (tree.search(key) != nullptr) {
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
                cout<< "Enter arrival: ";
                cin>> arr;
                cout<< "Enter duration: ";
                cin>> dur;
                cout<< "Enter price: ";
                cin>> pr;
                cout<< "Enter status (Scheduled/Delayed/Cancelled): ";
                cin>> stat;
                tree.insert(key, source, destination, airline, dep, arr, dur, pr, stat);
                break;
            case 2:
                if (tree.root == nullptr) {
                    cout << "Record is empty. Cannot delete.\n";
                    break;
                }
                cout<<"Enter Flight ID to delete: ";
                cin>>key;
                if (tree.search(key) != nullptr) {
                    tree.deleteNode(key);
                    cout << "Flight deleted successfully.\n";
                }
                else {
                    cout << "Flight ID not found.\n";
                }
                break;
            case 3:
                if (tree.root == nullptr) {
                    cout << "Record is empty. Cannot search.\n";
                    break;
                }
                cout<<"Enter Flight ID to search: ";
                cin>>key;
                if(tree.search(key) != nullptr)
                    cout<<"Flight found.\n";
                else
                    cout<<"Flight not found.\n";
                break;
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
                    cout << "Record is empty. Cannot calculate.\n";
                    break;
                }
                cout<<"Enter Flight ID to calculate ETA: ";
                cin>>key;
                Node* flight = tree.search(key);
                if (flight != nullptr) {
                    int eta = tree.CalculateETA(flight->departure, flight->duration);
                    int actualArrival = tree.tominutes(flight->arrival);
                    if (actualArrival < eta) {
                        cout << "Delayed." << endl;
                    } else if (actualArrival > eta){
                        cout << "Early. " << endl;
                    }
                    else{
                        cout << "On-Time." << endl;
                    }
                } else {
                    cout<<"Flight not found.\n";
                }
            
                break;
            }
            case 6:
                if (tree.root == nullptr) {
                    cout << "Record is empty. Cannot display performance summary.\n";
                    break;
                }
                cout<<"Enter Airline name to display performance summary: ";
                cin>>airline;
                tree.displayAirlinePerformance(airline);
                break;    
            case 7:
                tree.saveFlights();
                break;
            case 8:
                tree.loadFlights();
                break;
            case 9:
                tree.saveFlights(); // Save flights before exiting
                cout<<"Exiting...\n";
                break;
            default:
                cout<<"Invalid choice. Try again.\n";
        }

    } while (choice != 9);

    return 0;
}
