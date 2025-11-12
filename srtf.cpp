#include <iostream>
#include <vector>
#include <climits> // For INT_MAX
#include <string>  // For to_string()

using namespace std;

// Struct for process data
struct Process {
    int id;
    int at; // Arrival Time
    int bt; // Burst Time
    int rt; // Remaining Time
    int wt; // Waiting Time
};

// Struct to hold a compressed Gantt chart block
struct GanttBlock {
    int pid;
    int startTime;
    int endTime;
};

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> processes(n);

    for (int i = 0; i < n; i++) {
        processes[i].id = i + 1;
        cout << "Enter arrival time and burst time for P" << processes[i].id << ": ";
        cin >> processes[i].at >> processes[i].bt;
        processes[i].rt = processes[i].bt;
        processes[i].wt = 0;
    }

    // *** ADDED: Log for building the Gantt chart ***
    // We'll store {time, process_id}. -1 means IDLE.
    vector<pair<int, int>> ganttLog;

    int complete = 0;
    int t = 0; // Current time
    float total_wt = 0;

    while (complete != n) {
        int shortest = -1; 
        int minm = INT_MAX; 

        for (int j = 0; j < n; j++) {
            if (processes[j].at <= t && processes[j].rt > 0 && processes[j].rt < minm) {
                minm = processes[j].rt;
                shortest = j;
            }
        }

        if (shortest == -1) {
            // *** ADDED: Log IDLE time ***
            ganttLog.push_back({t, -1});
            t++;
            continue;
        }

        // *** ADDED: Log the execution ***
        ganttLog.push_back({t, processes[shortest].id});
        
        processes[shortest].rt--;

        if (processes[shortest].rt == 0) {
            complete++;
            int finish_time = t + 1;
            processes[shortest].wt = finish_time - processes[shortest].at - processes[shortest].bt;

            if (processes[shortest].wt < 0) {
                processes[shortest].wt = 0;
            }
            total_wt += processes[shortest].wt;
        }
        t++;
    }

    // ***
    // *** NEW SECTION: Build and Print Gantt Chart
    // ***
    cout << "\n--- Gantt Chart (Execution Sequence) ---" << endl;
    if (ganttLog.empty()) {
        cout << "(No execution)" << endl;
    } else {
        // 1. Compress the log
        vector<GanttBlock> compressedGantt;
        int currentPID = ganttLog[0].second;
        int startTime = ganttLog[0].first;

        for (int i = 1; i < ganttLog.size(); i++) {
            if (ganttLog[i].second != currentPID) {
                // Process changed, log the previous block
                compressedGantt.push_back({currentPID, startTime, ganttLog[i].first});
                // Start new block
                currentPID = ganttLog[i].second;
                startTime = ganttLog[i].first;
            }
        }
        // Add the final block (which runs until the final time 't')
        compressedGantt.push_back({currentPID, startTime, t});

        // 2. Print the simple chart
        cout << compressedGantt[0].startTime; // Print the starting time

        for (const auto& block : compressedGantt) {
            string pidStr = (block.pid == -1) ? "[IDLE]" : "[P" + to_string(block.pid) + "]";
            cout << " -> " << pidStr << " -> " << block.endTime;
        }
        cout << endl;
    }


    // --- Final Results ---
    cout << "\n--- Final Results ---" << endl;
    cout << "Process\tAT\tBT\tWT\n";
    for (int i = 0; i < n; i++) {
        cout << "P" << processes[i].id << "\t"
             << processes[i].at << "\t"
             << processes[i].bt << "\t"
             << processes[i].wt << endl;
    }

    cout << "Average Waiting Time = " << (total_wt / n) << endl;

    return 0;
}