#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <limits>
#include <iomanip>
#include <chrono>
#include <algorithm>

using namespace std;

class AirportGraph {
private:
    vector<string> airports;
    vector<vector<int>> adj;

    int indexOf(const string& name) const {
        for (int i = 0; i < (int)airports.size(); ++i)
            if (airports[i] == name) return i;
        return -1;
    }

public:
    void addAirport(const string& name) {
        if (indexOf(name) != -1) {
            cout << "Airport already exists.\n";
            return;
        }
        airports.push_back(name);
        adj.push_back(vector<int>());
        cout << "Airport added successfully.\n";
    }

    void addFlight(const string& from, const string& to) {
        int u = indexOf(from), v = indexOf(to);
        if (u == -1 || v == -1) {
            cout << "Invalid airport name. Add both airports first.\n";
            return;
        }
        if (find(adj[u].begin(), adj[u].end(), v) != adj[u].end()) {
            cout << "This direct flight already exists.\n";
            return;
        }
        adj[u].push_back(v); // Directed edge: from -> to only
        cout << "Direct flight added: " << from << " -> " << to << "\n";
    }

    bool bfsReachable(const string& source, const string& destination) const {
        int s = indexOf(source), d = indexOf(destination);
        if (s == -1 || d == -1) return false;

        vector<bool> visited(airports.size(), false);
        queue<int> q;
        visited[s] = true;
        q.push(s);

        while (!q.empty()) {
            int u = q.front(); q.pop();
            if (u == d) return true;
            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
        return false;
    }

    bool dfsReachable(const string& source, const string& destination) const {
        int s = indexOf(source), d = indexOf(destination);
        if (s == -1 || d == -1) return false;

        vector<bool> visited(airports.size(), false);
        stack<int> st;
        st.push(s);

        while (!st.empty()) {
            int u = st.top(); st.pop();
            if (visited[u]) continue;
            visited[u] = true;
            if (u == d) return true;
            for (int v : adj[u])
                if (!visited[v]) st.push(v);
        }
        return false;
    }

    vector<vector<bool>> transitiveClosure() const {
        int n = (int)airports.size();
        vector<vector<bool>> reach(n, vector<bool>(n, false));
        for (int i = 0; i < n; ++i) {
            reach[i][i] = true; // A zero-flight journey reaches the same airport.
            for (int v : adj[i]) reach[i][v] = true;
        }

        // Warshall's algorithm
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    reach[i][j] = reach[i][j] || (reach[i][k] && reach[k][j]);

        return reach;
    }

    void showAirports() const {
        cout << "\nAirports (use exact names):\n";
        for (const auto& name : airports) cout << " - " << name << "\n";
    }

    void showFlights() const {
        cout << "\nDirect flights:\n";
        bool any = false;
        for (int u = 0; u < (int)adj.size(); ++u)
            for (int v : adj[u]) {
                cout << " - " << airports[u] << " -> " << airports[v] << "\n";
                any = true;
            }
        if (!any) cout << "No flights have been added.\n";
    }

    void showClosure() const {
        if (airports.empty()) {
            cout << "Add airports first.\n";
            return;
        }
        auto reach = transitiveClosure();
        cout << "\nTransitive Closure (1 = reachable, 0 = not reachable)\n";
        cout << setw(14) << " ";
        for (const auto& name : airports) cout << setw(10) << name;
        cout << "\n";
        for (int i = 0; i < (int)airports.size(); ++i) {
            cout << setw(14) << airports[i];
            for (int j = 0; j < (int)airports.size(); ++j)
                cout << setw(10) << (reach[i][j] ? 1 : 0);
            cout << "\n";
        }
    }

    void query() const {
        string source, destination;
        cout << "Source airport: ";
        getline(cin >> ws, source);
        cout << "Destination airport: ";
        getline(cin >> ws, destination);

        if (indexOf(source) == -1 || indexOf(destination) == -1) {
            cout << "Unknown airport. Check the airport list and try again.\n";
            return;
        }
        bool b = bfsReachable(source, destination);
        bool d = dfsReachable(source, destination);
        cout << "BFS result: " << (b ? "REACHABLE" : "NOT REACHABLE") << "\n";
        cout << "DFS result: " << (d ? "REACHABLE" : "NOT REACHABLE") << "\n";
        cout << "Agreement check: " << ((b == d) ? "PASS" : "FAIL") << "\n";
    }

    void runDemo() {
        airports = {"Mumbai", "Delhi", "Bengaluru", "Chennai", "Kolkata"};
        adj.assign(5, {});
        adj[0] = {1}; // Mumbai -> Delhi
        adj[1] = {2}; // Delhi -> Bengaluru
        adj[2] = {3}; // Bengaluru -> Chennai
        adj[4] = {0}; // Kolkata -> Mumbai
        cout << "Demo network loaded.\n";
    }

    void menu() {
        int choice;
        do {
            cout << "\n===== AIRPORT CONNECTION FEASIBILITY CHECKER =====\n"
                 << "1. Add airport\n"
                 << "2. Add direct flight\n"
                 << "3. List airports and flights\n"
                 << "4. Check route using BFS and DFS\n"
                 << "5. Display transitive closure (Warshall)\n"
                 << "6. Load sample demonstration network\n"
                 << "0. Exit\n"
                 << "Enter choice: ";
            if (!(cin >> choice)) return;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (choice == 1) {
                string name;
                cout << "Airport name: ";
                getline(cin, name);
                addAirport(name);
            } else if (choice == 2) {
                string from, to;
                cout << "Flight FROM airport: "; getline(cin, from);
                cout << "Flight TO airport: "; getline(cin, to);
                addFlight(from, to);
            } else if (choice == 3) {
                showAirports(); showFlights();
            } else if (choice == 4) {
                query();
            } else if (choice == 5) {
                showClosure();
            } else if (choice == 6) {
                runDemo();
            } else if (choice == 0) {
                cout << "Thank you for using the checker.\n";
            } else {
                cout << "Invalid choice. Try again.\n";
            }
        } while (choice != 0);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    AirportGraph checker;
    cout << "Welcome! This program checks airport reachability, not ticket prices or shortest/cheapest routes.\n";
    checker.menu();
    return 0;
}
