#include <iostream>
#include <vector>
#include <string> 
using namespace std;

bool isSafe(vector<vector<int>> &Allocation, vector<vector<int>> &Max, vector<int> &Available, int n, int m) {
    vector<vector<int>> Need(n, vector<int>(m));
    vector<int> Work = Available;
    vector<bool> Finish(n, false);
    vector<int> safeSequence;

    // Calculate Need Matrix
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            Need[i][j] = Max[i][j] - Allocation[i][j];

    int count = 0;
    while (count < n) {
        bool found = false;
        for (int i = 0; i < n; i++) {
            if (!Finish[i]) {
                bool canAllocate = true;
                for (int j = 0; j < m; j++) {
                    if (Need[i][j] > Work[j]) {
                        canAllocate = false;
                        break;
                    }
                }
                if (canAllocate) {
                    for (int j = 0; j < m; j++)
                        Work[j] += Allocation[i][j];
                    safeSequence.push_back(i);
                    Finish[i] = true;
                    found = true;
                    count++;
                }
            }
        }
        if (!found) {
            cout << "\n System is in an UNSAFE state.\n";
            return false;
        }
    }

    cout << "\n System is in a SAFE state.\n";
    cout << "Safe Sequence: ";
    for (int i = 0; i < safeSequence.size(); i++) {
        cout << "P" << safeSequence[i];
        if (i != safeSequence.size() - 1)
            cout << " -> "; // Changed for clarity
    }
    cout << endl;
    return true;
}

int main() {
    int n, m;
    cout << "Enter number of processes: ";
    cin >> n;
    cout << "Enter number of resource types: ";
    cin >> m;

    if (n <= 0 || m <= 0) {
        cout << "Error: Number of processes and resources must be positive." << endl;
        return 1; // Exit with an error code
    }

    vector<vector<int>> Allocation(n, vector<int>(m));
    vector<vector<int>> Max(n, vector<int>(m));
    vector<int> Available(m);

    cout << "\nEnter Allocation Matrix:\n";
    for (int i = 0; i < n; i++) {
        cout << "P" << i << ": ";
        for (int j = 0; j < m; j++) {
            cin >> Allocation[i][j];
            // --- Input Validation Added ---
            if (Allocation[i][j] < 0) {
                cout << "Error: Allocation cannot be negative." << endl;
                return 1;
            }
        }
    }

    cout << "\nEnter Max Matrix:\n";
    for (int i = 0; i < n; i++) {
        cout << "P" << i << ": ";
        for (int j = 0; j < m; j++) {
            cin >> Max[i][j];
            if (Max[i][j] < 0) {
                cout << "Error: Max cannot be negative." << endl;
                return 1;
            }
            if (Allocation[i][j] > Max[i][j]) {
                cout << "Error: Process P" << i << " has Allocation ("
                     << Allocation[i][j] << ") > Max (" << Max[i][j]
                     << ") for resource " << j << "." << endl;
                return 1;
            }
        }
    }

    cout << "\nEnter Available Resources: ";
    for (int j = 0; j < m; j++) {
        cin >> Available[j];
        if (Available[j] < 0) {
            cout << "Error: Available resources cannot be negative." << endl;
            return 1;
        }
    }

    isSafe(Allocation, Max, Available, n, m);

    return 0;
}