#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<string> pid(n);
    vector<int> at(n), bt(n), remaining_bt(n), ct(n, 0), tat(n, 0), wt(n, 0);

    for (int i = 0; i < n; ++i) {
        cout << "Enter Process ID " << i + 1 << ": ";
        cin >> pid[i];
        cout << "Enter Arrival Time of " << pid[i] << ": ";
        cin >> at[i];
        cout << "Enter Burst Time of " << pid[i] << ": ";
        cin >> bt[i];
        remaining_bt[i] = bt[i];
    }

    int time = 0;
    int completed = 0;
    vector<string> gantt;
    vector<int> gantt_time = {0};

    while (completed < n) {
        int idx = -1;
        int min_bt = numeric_limits<int>::max();

        for (int i = 0; i < n; ++i) {
            if (at[i] <= time && remaining_bt[i] > 0 && remaining_bt[i] < min_bt) {
                min_bt = remaining_bt[i];
                idx = i;
            }
        }

        if (idx == -1) {
            gantt.push_back("IDLE");
            ++time;
            gantt_time.push_back(time);
        } else {
            gantt.push_back(pid[idx]);
            --remaining_bt[idx];
            ++time;
            gantt_time.push_back(time);
            if (remaining_bt[idx] == 0) {
                ct[idx] = time;
                ++completed;
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
    }

    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";
    for (int i = 0; i < n; ++i) {
        cout << pid[i] << '\t' << at[i] << '\t' << bt[i] << '\t' << ct[i] << '\t' << tat[i] << '\t' << wt[i] << '\n';
    }

    cout << "\nGantt Chart:\n|";
    for (const auto &g : gantt) {
        cout << ' ' << g << " |";
    }
    cout << "\n";
    for (int t : gantt_time) {
        cout << t << '\t';
    }
    cout << '\n';

    return 0;
}