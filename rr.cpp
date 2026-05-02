#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

int main() {
    int n, tq;
    cout << "Enter number of processes: ";
    cin >> n;
    cout << "Enter Time Quantum: ";
    cin >> tq;
    
    vector<string> pid(n);
    vector<int> at(n), bt(n), remaining_bt(n), ct(n, 0);
    vector<bool> visited(n, false);
    vector<string> gantt;
    vector<int> gantt_time = {0};
    
    for (int i = 0; i < n; i++) {
        cout << "Enter Process ID " << (i + 1) << ": ";
        cin >> pid[i];
        cout << "Enter Arrival Time of " << pid[i] << ": ";
        cin >> at[i];
        cout << "Enter Burst Time of " << pid[i] << ": ";
        cin >> bt[i];
    }
    
    remaining_bt = bt;
    queue<int> q;
    int time = 0;
    
    while (true) {
        for (int i = 0; i < n; i++) {
            if (at[i] <= time && !visited[i]) {
                q.push(i);
                visited[i] = true;
            }
        }
        
        if (q.empty()) {
            bool all_zero = true;
            for (int r : remaining_bt) {
                if (r != 0) {
                    all_zero = false;
                    break;
                }
            }
            if (all_zero) break;
            
            gantt.push_back("IDLE");
            time++;
            gantt_time.push_back(time);
            continue;
        }
        
        int i = q.front();
        q.pop();
        
        if (remaining_bt[i] > tq) {
            gantt.push_back(pid[i]);
            time += tq;
            remaining_bt[i] -= tq;
            gantt_time.push_back(time);
        } else {
            gantt.push_back(pid[i]);
            time += remaining_bt[i];
            remaining_bt[i] = 0;
            ct[i] = time;
            gantt_time.push_back(time);
        }
        
        for (int j = 0; j < n; j++) {
            if (at[j] <= time && !visited[j]) {
                q.push(j);
                visited[j] = true;
            }
        }
        
        if (remaining_bt[i] > 0) {
            q.push(i);
        }
        
        bool all_zero = true;
        for (int r : remaining_bt) {
            if (r != 0) {
                all_zero = false;
                break;
            }
        }
        if (all_zero) break;
    }
    
    vector<int> tat(n), wt(n);
    for (int i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
    }
    
    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";
    for (int i = 0; i < n; i++) {
        cout << pid[i] << "\t" << at[i] << "\t" << bt[i] << "\t" 
             << ct[i] << "\t" << tat[i] << "\t" << wt[i] << "\n";
    }
    
    cout << "\nGantt Chart:\n|";
    for (const string& g : gantt) {
        cout << " " << g << " |";
    }
    cout << "\n";
    for (int t : gantt_time) {
        cout << t << "\t";
    }
    cout << "\n";
    
    return 0;
}