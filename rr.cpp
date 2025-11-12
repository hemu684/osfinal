#include <iostream>
#include <queue>
#include <vector>
using namespace std;

struct Process {
    string name;
    int arrivalTime;
    int burstTime;
    int remainingTime;
    int waitingTime = 0;
    int turnaroundTime = 0;
    int completionTime = 0;
};

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> processes(n);
    for (int i = 0; i < n; i++) {
        cout << "Enter Process Name, Arrival Time, and Burst Time for Process " << i + 1 << ": ";
        cin >> processes[i].name >> processes[i].arrivalTime >> processes[i].burstTime;
        processes[i].remainingTime = processes[i].burstTime;
    }

    int timeQuantum;
    cout << "Enter Time Quantum: ";
    cin >> timeQuantum;

    queue<int> readyQueue;
    int currentTime = 0, completed = 0;
    vector<string> executionOrder;
    vector<bool> inQueue(n, false);

    readyQueue.push(0);
    inQueue[0] = true;
    currentTime = processes[0].arrivalTime;

    while (completed < n) {
        if (readyQueue.empty()) {
            for (int i = 0; i < n; i++) {
                if (processes[i].remainingTime > 0) {
                    currentTime = max(currentTime, processes[i].arrivalTime);
                    readyQueue.push(i);
                    inQueue[i] = true;
                    break;
                }
            }
        }

        int idx = readyQueue.front();
        readyQueue.pop();
        inQueue[idx] = false;

        executionOrder.push_back(processes[idx].name);

        int execTime = min(timeQuantum, processes[idx].remainingTime);
        processes[idx].remainingTime -= execTime;
        currentTime += execTime;

        for (int i = 0; i < n; i++) {
            if (i != idx && processes[i].remainingTime > 0 && processes[i].arrivalTime <= currentTime && !inQueue[i])
                readyQueue.push(i), inQueue[i] = true;
        }

        if (processes[idx].remainingTime == 0) {
            processes[idx].completionTime = currentTime;
            processes[idx].turnaroundTime = processes[idx].completionTime - processes[idx].arrivalTime;
            processes[idx].waitingTime = processes[idx].turnaroundTime - processes[idx].burstTime;
            completed++;
        } else {
            readyQueue.push(idx);
            inQueue[idx] = true;
        }
    }

    // Display Results
    cout << "\nProcess Execution Order: ";
    for (auto &p : executionOrder) cout << p << " ";

    cout << "\n\nProcess\tArrival\tBurst\tWaiting\tTurnaround";
    double totalWT = 0, totalTAT = 0;
    for (auto &p : processes) {
        cout << "\n" << p.name << "\t" << p.arrivalTime << "\t" << p.burstTime
             << "\t" << p.waitingTime << "\t" << p.turnaroundTime;
        totalWT += p.waitingTime;
        totalTAT += p.turnaroundTime;
    }

    cout << "\n\nAverage Waiting Time: " << totalWT / n;
    cout << "\nAverage Turnaround Time: " << totalTAT / n << endl;

    return 0;
}