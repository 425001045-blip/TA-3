#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <sstream>
#include <string>
#include <vector>
#include "AssetIndexes.h"
using namespace std;

AssetIndexes indexes;                        // asset records + BST + hash table (Member 2)

// Location letters (A-G) are only used inside the code. The screen always shows names.
const int DEPOT = 0;                         // Drainage Yard

struct Request { int id, asset, urgency, arrival; string desc; };

// ---- Binary heap of requests (Member 3) ----
// Highest urgency first. If urgency is equal, the earlier arrival goes first.
class RequestHeap {
private:
    vector<Request> data;

    // true if request a must be served before request b
    bool before(const Request& a, const Request& b) {
        if (a.urgency != b.urgency) return a.urgency > b.urgency;
        return a.arrival < b.arrival;
    }
    void moveUp(size_t i) {
        while (i > 0 && before(data[i], data[(i - 1) / 2])) {
            swap(data[i], data[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }
    void moveDown(size_t i) {
        for (;;) {
            size_t best = i, left = 2 * i + 1, right = 2 * i + 2;
            if (left < data.size() && before(data[left], data[best])) best = left;
            if (right < data.size() && before(data[right], data[best])) best = right;
            if (best == i) return;
            swap(data[i], data[best]);
            i = best;
        }
    }

public:
    bool empty() const { return data.empty(); }
    size_t size() const { return data.size(); }
    const Request& top() const { return data[0]; }      // look at the next request

    void push(const Request& r) {                       // add a request
        data.push_back(r);
        moveUp(data.size() - 1);
    }
    Request pop() {                                     // remove and return the next request
        Request next = data[0];
        data[0] = data.back();
        data.pop_back();
        if (!data.empty()) moveDown(0);
        return next;
    }
};

RequestHeap heap;

// ---- Graph + BFS queue -------
class Graph {
private:
    static const int V = 7;

    vector<int> adj[V];                      // adjacency list

    string locations[V] = {
        "Drainage Yard",
        "Canal Junction",
        "North Culvert",
        "Riverside Gate",
        "Market Drain",
        "Pumping Site",
        "Cutoff Creek"
    };

public:
    void addRoad(int u, int v) {             // two-way road link
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void displayLocations() {
        cout << "\n--- LOCATION LIST ---\n";

        for (int i = 0; i < V; i++) {
            cout << char('A' + i)
                 << " - " << locations[i] << endl;
        }
    }

    void displayRoads() {
        cout << "\n--- TWO-WAY ROAD LINKS ---\n";

        for (int i = 0; i < V; i++) {
            for (int neighbor : adj[i]) {
                if (i < neighbor) {
                    cout << char('A' + i)
                         << " <--> "
                         << char('A' + neighbor) << endl;
                }
            }
        }
    }

    // small helpers so the menu can use names.
    int count() const { return V; }
    string nameOf(int i) const { return locations[i]; }
    int indexOfName(const string& name) const {
        for (int i = 0; i < V; i++)
            if (locations[i] == name) return i;
        return -1;
    }

    // Same BFS as before, but it RETURNS the path (start ... destination)
    // so dispatch can use it. Empty list = invalid location or no route.
    vector<int> findRoute(int start, int destination) {
        if (start < 0 || start >= V ||
            destination < 0 || destination >= V) {
            return vector<int>();
        }

        bool visited[V] = {false};
        int parent[V];

        for (int i = 0; i < V; i++)
            parent[i] = -1;

        queue<int> q;

        visited[start] = true;
        q.push(start);

        while (!q.empty()) {
            int current = q.front();
            q.pop();

            if (current == destination)
                break;

            for (int neighbor : adj[current]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    parent[neighbor] = current;
                    q.push(neighbor);
                }
            }
        }

        if (!visited[destination])
            return vector<int>();

        vector<int> path;

        for (int v = destination; v != -1; v = parent[v])
            path.push_back(v);

        reverse(path.begin(), path.end());
        return path;
    }

    // Prints the route (location names only) and the number of road links.
    void BFS(int start, int destination) {
        if (start < 0 || start >= V ||
            destination < 0 || destination >= V) {
            cout << "Invalid location.\n";
            return;
        }

        vector<int> path = findRoute(start, destination);

        if (path.empty()) {
            cout << "\nNo available route between "
                 << locations[start] << " and "
                 << locations[destination] << ".\n";
            return;
        }

        cout << "\n--- SHORTEST ROUTE USING BFS ---\n";

        for (int i = 0; i < (int)path.size(); i++) {
            cout << locations[path[i]];

            if (i != (int)path.size() - 1)
                cout << " -> ";
        }

        cout << "\nTotal road links: "
             << path.size() - 1 << endl;
    }
};

Graph graph;

// ---- Insertion sort by name, ties by ID ----
bool lessAsset(const Asset* a, const Asset* b) { return a->name != b->name ? a->name < b->name : a->id < b->id; }
void sortByName(vector<const Asset*>& v) {
    for (size_t i = 1; i < v.size(); ++i)
        for (size_t j = i; j > 0 && lessAsset(v[j], v[j - 1]); --j) swap(v[j], v[j - 1]);
}

// ---- Requests ----
set<int> usedIds; int nextArrival = 1, nextId = 101;
string addRequest(int id, int asset, int urg, string desc) {
    int steps;
    if (urg < 1 || urg > 5) return "Urgency must be 1 to 5.";
    if (!indexes.searchHash(asset, steps)) return "Asset " + to_string(asset) + " does not exist.";
    if (id <= 0) id = nextId;
    if (!usedIds.insert(id).second) return "Request ID already used.";
    nextId = max(nextId, id + 1);
    Request r = {id, asset, urg, nextArrival++, desc.empty() ? "Service request" : desc};
    heap.push(r);
    return "";
}
vector<int> routeFor(const Request& r) {
    int steps; Asset* a = indexes.searchHash(r.asset, steps);
    return graph.findRoute(DEPOT, a->location - 'A');
}

// ---- Input / output helpers ----
void printAsset(const Asset& a) { cout << a.id << " | " << a.name << " | " << graph.nameOf(a.location - 'A') << " | " << a.status << "\n"; }
string ask(const string& p) { cout << p << flush; string s; if (!getline(cin, s)) { cout << "\nGoodbye.\n"; exit(0); } return s; }
int askInt(const string& p, int lo, int hi) {
    for (;;) { try { int v = stoi(ask(p)); if (v >= lo && v <= hi) return v; } catch (...) {} cout << "  Enter " << lo << "-" << hi << ".\n"; }
}
char placeFromName(const string& name) {     // location name typed by the user -> internal code, 0 if unknown
    int i = graph.indexOfName(name);
    return i < 0 ? 0 : 'A' + i;
}

void loadDemoData() {
    graph.addRoad(0, 1); graph.addRoad(1, 2); graph.addRoad(0, 2);    // Drainage Yard, Canal Junction, North Culvert
    graph.addRoad(2, 3); graph.addRoad(3, 4); graph.addRoad(4, 5);    // Riverside Gate, Market Drain, Pumping Site
                                                                      // Cutoff Creek (6) has no roads: isolated

    ostringstream quiet;                     // hide Member 2's "added" messages while loading
    streambuf* old = cout.rdbuf(quiet.rdbuf());
    // IDs 1001, 1011 and 1021 share a hash bucket (id % 10 = 1). 1021 and 1033 share a name.
    indexes.addAsset(Asset(1042, "Market Catch Basin", 'E', "Overflowing"));
    indexes.addAsset(Asset(1001, "North Culvert Main", 'C', "Blocked"));
    indexes.addAsset(Asset(1017, "Canal Catch Basin", 'B', "Operational"));
    indexes.addAsset(Asset(1011, "Riverside Drainage Gate", 'D', "Sticking"));
    indexes.addAsset(Asset(1025, "Pump Intake Gate", 'F', "Operational"));
    indexes.addAsset(Asset(1008, "Yard Catch Basin", 'A', "Needs cleaning"));
    indexes.addAsset(Asset(1033, "Culvert Inspection Point", 'B', "Operational"));
    indexes.addAsset(Asset(1050, "Cutoff Creek Culvert", 'G', "Needs inspection"));
    indexes.addAsset(Asset(1004, "Market Drainage Gate", 'E', "Operational"));
    indexes.addAsset(Asset(1029, "North Catch Basin", 'C', "Operational"));
    indexes.addAsset(Asset(1021, "Culvert Inspection Point", 'F', "Operational"));
    indexes.addAsset(Asset(1046, "Cutoff Creek Gate", 'G', "Operational"));
    cout.rdbuf(old);

    // R102 and R104 are an equal-priority pair (5). R105 is at Cutoff Creek (unreachable).
    addRequest(101, 1008, 2, "Routine grate cleaning");  addRequest(102, 1001, 5, "Blocked culvert, rising water");
    addRequest(103, 1011, 3, "Gate sticking");           addRequest(104, 1042, 5, "Market basin overflowing");
    addRequest(105, 1050, 4, "Inspection at Cutoff Creek"); addRequest(106, 1025, 2, "Routine pump gate check");
}

int main() {
    loadDemoData();
    for (;;) {
        cout << "\n=== SMART CITY MENU ===\n";
        cout << "1 Asset entry\n";
        cout << "2 Lookup\n";
        cout << "3 Ordered listing\n";
        cout << "4 Request entry\n";
        cout << "5 Queue preview\n";
        cout << "6 Route preview\n";
        cout << "7 Dispatch\n";
        cout << "8 Sorted report\n";
        cout << "9 Exit\n";
        int c = askInt("Enter The Desire number (1-9): ", 1, 9), steps = 0, steps2 = 0;
        if (c == 1) {
            cout << "Locations: ";
            for (int i = 0; i < graph.count(); ++i) cout << graph.nameOf(i) << (i == graph.count() - 1 ? "\n" : ", ");
            int id = askInt("ID: ", 1, 999999); string name = ask("Name: "); char loc = placeFromName(ask("Location name: "));
            if (name.empty() || !loc) cout << "Rejected: name cannot be empty and the location must be one of the listed names.\n";
            else indexes.addAsset(Asset(id, name, loc, "Needs inspection"));
        } else if (c == 2) {
            int id = askInt("ID: ", 1, 999999);
            Asset *b = indexes.searchBST(id, steps), *h = indexes.searchHash(id, steps2);
            if (!b || !h) { cout << "Not found.\n"; continue; }
            printAsset(*b);
            cout << "BST visited " << steps << " node(s); hash checked " << steps2 << " entr" << (steps2 == 1 ? "y" : "ies")
                 << ". " << (b == h ? "Same record from both.\n" : "INDEXES DISAGREE!\n");
            if (steps2 > 1) { cout << "Collision: several IDs share this bucket.\n"; indexes.displayHash(); }
        } else if (c == 3) {
            indexes.displayBST();
        } else if (c == 4) {
            int a = askInt("Asset ID: ", 1, 999999), u = askInt("Urgency 1-5: ", 1, 5);
            string e = addRequest(0, a, u, ask("Description: ")); cout << (e.empty() ? "Request accepted.\n" : "Rejected: " + e + "\n");
        } else if (c == 5) {
            if (heap.empty()) { cout << "No pending requests.\n"; continue; }
            RequestHeap copy = heap; int n = 1;          // pop a copy so the real queue stays the same
            while (!copy.empty()) { Request r = copy.pop(); cout << n++ << ". R" << r.id << " urgency " << r.urgency << " arrival " << r.arrival << " asset " << r.asset << " - " << r.desc << "\n"; }
        } else if (c == 6) {
            if (heap.empty()) { cout << "No pending requests.\n"; continue; }
            Request r = heap.top(); vector<int> p = routeFor(r); cout << "Next: R" << r.id << " - " << r.desc << "\n";
            if (p.empty()) cout << "  No route from " << graph.nameOf(DEPOT) << ": asset " << r.asset << " is at an unreachable location. Request stays pending.\n";
            else { int st; Asset* a = indexes.searchHash(r.asset, st); graph.BFS(DEPOT, a->location - 'A'); }
        } else if (c == 7) {
            vector<Request> held; bool done = false;
            while (!heap.empty() && !done) {
                Request r = heap.pop(); vector<int> p = routeFor(r);
                if (p.empty()) { cout << "Skipped R" << r.id << " (unreachable, stays pending)\n"; held.push_back(r); continue; }
                Asset* a = indexes.searchHash(r.asset, steps); a->status = "Dispatched (R" + to_string(r.id) + ")";
                cout << "Dispatched R" << r.id << " for " << a->name << "\n"; graph.BFS(DEPOT, a->location - 'A');
                cout << "  Status via BST: " << indexes.searchBST(a->id, steps)->status << " | via hash: " << indexes.searchHash(a->id, steps2)->status << "\n";
                done = true;
            }
            for (size_t i = 0; i < held.size(); ++i) heap.push(held[i]);   // keeps original arrival number
            if (!done) cout << "Nothing dispatched.\n";
        } else if (c == 8) {
            vector<const Asset*> v; indexes.getAllAssets(v);
            sortByName(v); for (size_t i = 0; i < v.size(); ++i) printAsset(*v[i]);
        } else return 0;
    }
}
