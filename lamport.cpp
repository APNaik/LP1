#include <iostream>
#include <thread>
#include <mutex>
#include <queue>
#include <algorithm>
#include <chrono>
using namespace std;

struct Message {
    int sender;
    int timestamp;
};

mutex mtx;
queue<Message> messageQueue;

int LC[3] = {0, 0, 0};  // logical clocks for P1, P2, P3

void send(int sender) {
    lock_guard<mutex> lock(mtx);
    LC[sender]++;
    messageQueue.push({sender, LC[sender]});
    cout << "P" << sender+1 << " sends message (TS=" << LC[sender] << ")\n";
}

void receive(int receiver) {
    lock_guard<mutex> lock(mtx);
    if (!messageQueue.empty()) {
        Message msg = messageQueue.front();
        messageQueue.pop();

        LC[receiver] = max(LC[receiver], msg.timestamp) + 1;
        cout << "P" << receiver+1 << " receives message from P" 
             << msg.sender+1 << " (msgTS=" << msg.timestamp 
             << ") => LC=" << LC[receiver] << "\n";
    }
}

void process(int id) {
    // Internal event
    this_thread::sleep_for(chrono::milliseconds(100 * (id + 1)));
    LC[id]++;
    cout << "P" << id+1 << " internal event => LC=" << LC[id] << endl;

    // Simulate message passing in a chain: P1 -> P2 -> P3
    if (id == 0) {
        send(0);
    } else if (id == 1) {
        this_thread::sleep_for(chrono::milliseconds(150));
        receive(1);
        send(1);
    } else if (id == 2) {
        this_thread::sleep_for(chrono::milliseconds(300));
        receive(2);
    }

    // Another internal event
    LC[id]++;
    cout << "P" << id+1 << " internal event => LC=" << LC[id] << endl;
}

int main() {
    thread p1(process, 0);
    thread p2(process, 1);
    thread p3(process, 2);

    p1.join();
    p2.join();
    p3.join();

    cout << "\nFinal Logical Clocks:\n";
    cout << "P1=" << LC[0] << ", P2=" << LC[1] << ", P3=" << LC[2] << endl;
    return 0;
}
