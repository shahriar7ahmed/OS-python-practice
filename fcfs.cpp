// Converted FCFS Python script to C++
#include <bits/stdc++.h>
using namespace std;

struct Process {
    string id;
    int at;
    int bt;
    int ct;
    int tat;
    int wt;
    int idx; // original order
};

int main() {
    int n;
    cout << "Enter number of processes: ";
    if(!(cin >> n)) return 0;
    string dummy;
    getline(cin, dummy); // consume newline

    vector<Process> proc;
    proc.reserve(n);
    for (int i = 0; i < n; ++i) {
        Process p;
        cout << "Enter Process ID " << i+1 << ": ";
        getline(cin, p.id);
        cout << "Enter Arrival Time of " << p.id << ": ";
        cin >> p.at;
        cout << "Enter Burst Time of " << p.id << ": ";
        cin >> p.bt;
        getline(cin, dummy); // consume newline
        p.ct = p.tat = p.wt = 0;
        p.idx = i;
        proc.push_back(p);
    }

    stable_sort(proc.begin(), proc.end(), [](const Process &a, const Process &b){
        return a.at < b.at;
    });

    int time = 0;
    vector<string> gantt;
    vector<int> gantt_time;
    gantt_time.push_back(0);

    for (int i = 0; i < n; ++i) {
        if (time < proc[i].at) {
            gantt.push_back("IDLE");
            time = proc[i].at;
            gantt_time.push_back(time);
        }
        gantt.push_back(proc[i].id);
        time += proc[i].bt;
        proc[i].ct = time;
        gantt_time.push_back(time);
    }

    for (int i = 0; i < n; ++i) {
        proc[i].tat = proc[i].ct - proc[i].at;
        proc[i].wt = proc[i].tat - proc[i].bt;
    }

    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";
    for (int i = 0; i < n; ++i) {
        cout << proc[i].id << '\t' << proc[i].at << '\t' << proc[i].bt << '\t'
             << proc[i].ct << '\t' << proc[i].tat << '\t' << proc[i].wt << '\n';
    }

    cout << "\nGantt Chart:\n";
    cout << "|";
    for (auto &g : gantt) cout << " " << g << " |";
    cout << "\n";
    for (auto t : gantt_time) cout << t << '\t';
    cout << "\n";

    return 0;
}