#include<iostream>
#include<vector>
#include<string>
using namespace std;

struct Process {
    int pid;
    int BT;
    int AT;
    int WT;
    int TAT;
    int CT;
    bool isCompleted;
};

vector<int>sjf_scheduling(vector<Process>& processes, int n) {
    int completed = 0, currentTime = 0;
    vector<int> sequence;

    while (completed < n) {
        int idx = -1;
        int minBT = INT32_MAX;

        for (int i = 0; i < n; i++) {
            if (processes[i].AT <= currentTime && !processes[i].isCompleted) {
                if (processes[i].BT < minBT) {
                    minBT = processes[i].BT;
                    idx = i;
                }
                if (processes[i].BT == minBT) {
                    if (processes[i].AT < processes[idx].AT) {
                        idx = i;
                    }
                }
            }
        }

        if (idx != -1) {
            processes[idx].CT = currentTime + processes[idx].BT;
            processes[idx].TAT = processes[idx].CT - processes[idx].AT;
            processes[idx].WT = processes[idx].TAT - processes[idx].BT;
            processes[idx].isCompleted = true;
            completed++;
            currentTime = processes[idx].CT;
            sequence.push_back(processes[idx].pid);
        } else {
            currentTime++;
        }
    }

    return sequence;
}
int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> processes(n);

    for(int i = 0; i < n; i++) {
        processes[i].pid = i + 1;
        cout << "Enter Arrival Time for Process " << processes[i].pid << ": ";
        cin >> processes[i].AT;
        cout << "Enter Burst Time for Process " << processes[i].pid << ": ";
        cin >> processes[i].BT;
        processes[i].isCompleted = false;
    }

    vector<int> sequence = sjf_scheduling(processes, n);

    double totalWT = 0.0, totalTAT = 0.0;

    cout << "\nProcess\tAT\tBT\tWT\tTAT\n";
    cout << "----------------------------------------\n";
    
    for(int i = 0; i < n; i++) {
        cout << "P" << processes[i].pid << "\t" 
                 << processes[i].AT << "\t" 
                 << processes[i].BT << "\t" 
                 << processes[i].WT << "\t" 
                 << processes[i].TAT << endl;

        totalWT += processes[i].WT;
        totalTAT += processes[i].TAT;
    }

    cout << "\nExecution Sequence: \n";
    for(int pid : sequence) {
        std::cout << "P" << pid << " ";
    }
    cout << std::endl;
    cout << "\nAverage Waiting Time: " << totalWT / n << std::endl;
    cout << "Average Turnaround Time: " << totalTAT / n << std::endl;

    return 0;
}