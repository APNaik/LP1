#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>

using namespace std;

struct process{
    int id;
    int AT, BT, CT, TAT, WT;
};

void roundRobin(vector<process> &processes, int ts=3) {
    int time = 0;
    int n = processes.size();

    sort(processes.begin(), processes.end(), [](process a, process b){
        return a.AT < b.AT;
    });

    queue<int> readyQ;
    int i = 0;
    readyQ.push(i);
    time = processes[i].AT;
    i++;

    vector<int> remBT(n);
    for(int j = 0; j < n; j++) remBT[j] = processes[j].BT;

    while(!readyQ.empty()) {
        int ind = readyQ.front();
        readyQ.pop();

        if(time < processes[ind].AT)
            time = processes[ind].AT;

        int exec = min(ts, remBT[ind]);
        remBT[ind] -= exec;
        time += exec;

        // enqueue new arrivals
        while(i < n && processes[i].AT <= time) {
            readyQ.push(i);
            i++;
        }

        if(remBT[ind] > 0) {
            readyQ.push(ind);
        } else {
            processes[ind].CT = time;
        }

        if(readyQ.empty() && i < n) {
            readyQ.push(i);
            time = processes[i].AT;
            i++;
        }
    }
}


int main(){
    vector<process> processes;
    process p1 {};
    p1.AT = 2;
    p1.BT = 2;
    p1.id = 1;
    processes.push_back(p1);
    process p2 {};
    p2.AT = 0;
    p2.BT = 5;
    p2.id = 2;
    processes.push_back(p2);
    process p3 {};
    p3.AT = 5;
    p3.BT = 7;
    p3.id = 3;
    processes.push_back(p3);

    roundRobin(processes, 3);
    processes[0].TAT = processes[0].CT-processes[0].AT;
    processes[1].TAT = processes[1].CT-processes[1].AT;
    processes[2].TAT = processes[2].CT-processes[2].AT;
    processes[0].WT = processes[0].TAT-processes[0].BT;
    processes[1].WT = processes[1].TAT-processes[1].BT;
    processes[2].WT = processes[2].TAT-processes[2].BT;
    cout << "ID\tCT\tTAT\tWT\n";
    cout << processes[0].id << "\t" << processes[0].CT << "\t" << processes[0].TAT << "\t" << processes[0].WT << "\n"
         << processes[1].id << "\t" << processes[1].CT << "\t" << processes[1].TAT << "\t" << processes[1].WT << "\n"
         << processes[2].id << "\t" << processes[2].CT << "\t" << processes[2].TAT << "\t" << processes[2].WT << "\n";
    return 0;
}