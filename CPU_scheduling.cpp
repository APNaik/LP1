//============================================================================
// Name        : CPU.cpp
// Author      : 
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C++, Ansi-style
//============================================================================

#include <iostream>
#include <vector>
#include <queue>
#include <map>
using namespace std;

class Process{
	int id, AT, CT, BT, TAT, WT;
	friend pair<float,float> scheduleFCFS(vector<Process *> &p);
	friend pair<float,float> scheduleSJF(vector<Process *> &p);
	friend pair<float,float> scheduleRR(vector<Process *> &p, int timeSlice);
public:
	Process(int a, int b, int i){
		AT = a;
		BT = b;
		id = i;
		CT = -1;
		TAT = -1;
		WT = -1;
	}
};

pair<float,float> scheduleFCFS(vector<Process *>& p){
	pair<float, float> ans;     // Pair will contain the average waiting time and average turn around time
	int sum = 0;
	sum = sum + p[0]->AT;
    for(int i = 0;i<p.size();i++){
    	sum = sum + p[i]->BT;
	    p[i]->CT = sum;
	    p[i]->TAT = p[i]->CT - p[i]->AT;
	    p[i]->WT = p[i]->TAT - p[i]->BT;
	    if(i+1 < p.size() && sum<p[i+1]->AT){
	        int t = p[i+1]->AT-sum;
            sum = sum+t;
	    }
	}
    ans.first = ans.second = 0;
    for(int i=0; i<p.size(); i++){
    	ans.first += p[i]->WT;
    	ans.second += p[i]->TAT;
    }
    ans.first /= p.size();
    ans.second /= p.size();
	return ans;
}

pair<float, float> scheduleSJF(vector<Process *> &p){
	pair<float, float> ans;
	for(int i=0; i<p.size(); i++){
		for(int j=0; j<p.size()-1; j++){
			if(p[j]->BT > p[j+1]->BT){
				swap(p[j], p[j+1]);
			}
		}
	}

	p[0]->WT = 0;
	p[0]->TAT = p[0]->BT;
	ans.first = ans.second = 0;
	ans.first += p[0]->WT;
	ans.second += p[0]->TAT;
	for(int i=1; i<p.size(); i++){
		p[i]->WT = p[i-1]->WT + p[i-1]->BT;
		p[i]->TAT = p[i]->WT + p[i]->BT;
		ans.first += p[i]->WT;
		ans.second += p[i]->TAT;
	}

	ans.first /= p.size();
	ans.second /= p.size();
	
	return ans;
}

pair<float, float> scheduleRR(vector<Process *> &p, int timeSlice){
	pair<float, float> ans;
	for(int i=0; i<p.size(); i++){
		for(int j=0; j<p.size()-1; j++){
			if(p[j]->AT > p[j+1]->AT){
				swap(p[j], p[j+1]);
			}
		}
	}
	queue<Process *> ready;
	map<Process *, int> waits;
	map<Process *, int> bursts;
	map<Process *, int> arrivals;
	for(int i=0; i<p.size(); i++){
		bursts[p[i]] = p[i]->BT;
		arrivals[p[i]] = p[i]->AT;
		waits[p[i]] = p[i]->WT;
	}
	ready.push(p[0]);
	int time = 0;
	int ind = 0;
	while(!ready.empty()){
		Process *curr = ready.front();
		ready.pop();
		if(bursts[curr] <= timeSlice){
			time += bursts[curr];
			curr->CT = time;
			curr->TAT = curr->CT - curr->AT;
			curr->WT = curr->TAT - curr->BT;
			ind++;
			if(ind<p.size()) ready.push(p[ind]);
		}
		else{
			time += timeSlice;
			bursts[curr] -= timeSlice;
			int t = arrivals[curr];
			arrivals[curr] = time;
			waits[curr] = time - t;
			ind++;
			if(ind<p.size()) ready.push(p[ind]);
			ready.push(curr);
		}
	}
	for(int i=0; i<p.size(); i++){
		ans.first += waits[p[i]];
		ans.second += p[i]->TAT;
	}
	ans.first /= p.size();
	ans.second /= p.size();
	return ans;
}

int main() {
	int numProcesses;
	cout << "How many processes do you want to schedule? "; cin >> numProcesses;
	vector<Process *> processes;
	int arrival, burst;
	for(int i=0; i<numProcesses; i++){
		cout << "Enter the arrival time of " << i+1 << " process: "; cin >> arrival;
		cout << "enter the burst time of " << i+1 << " process: "; cin >> burst;
		Process *p = new Process(arrival, burst, i+1);
		processes.push_back(p);
	}
	pair<float, float> ans = scheduleFCFS(processes);
	cout << "Avg wt fcfs " << ans.first << endl;
	cout << "Avg tat fcfs " << ans.second << endl;
	ans = scheduleSJF(processes);
	cout << "Avg wt sjf " << ans.first << endl;
	cout << "Avg tat sjf " << ans.second << endl;
	ans = scheduleRR(processes, 2);
	cout << "Avg wt rr " << ans.first << endl;
	cout << "Avg tat rr " << ans.second << endl;
	return 0;
}