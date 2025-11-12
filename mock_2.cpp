/*
============================================================
This is a program to simulate page replacement strategies:
1. Best fit
2. First fit
3. Next fit
============================================================
*/


#include <iostream>
#include <vector>
#include <cstdlib>
#include <climits>

using namespace std;

// <index, size> | index => 0 -> 14
const vector<int> slots = {1, 3, 4, 6, 12, 13, 20, 6, 16, 11, 30, 18, 15, 23, 24};
// Busy slots
vector<bool> busy(15, false);

int bestFit(int size){
    int bfit = -1;
    int diff = INT_MAX;
    for(int i=0; i<slots.size(); i++){
        if(busy[i] || slots[i] < size){
            continue;
        }
        diff = min(diff, slots[i] - size);
        if(diff == slots[i] - size) bfit = i;
    }
    return bfit;
}

int firstFit(int size){
    for(int i=0; i<slots.size(); i++){
        if(!busy[i] && slots[i] >= size){
            return i;
        }
    }
    return -1;
}

int nextFit(int size){
    for(int i=slots.size()-1; i>=0; i--){
        if(!busy[i] && slots[i] >= size){
            return i;
        }
    }
    return -1;
}

int main(){
    // 8 random slots marked as busy
    cout << "Busy slots: \n";
    for(int i=0; i<8; i++){
        int r = rand() % 15;
        busy[r] = true;
        cout << r << " ";
    }
    cout << endl;
    int proc_size, choice, slot;
    while(true){
        cout << "Enter the size of process for memory allocation: "; cin >> proc_size;
        cout << "Enter you choice: \n1. Best fit\n2. First fit\n3. Next fit\n4. Comparison\n5. Exit\n";
        cin >> choice;
        switch(choice){
            case 1:
                slot = bestFit(proc_size);
                if(slot != -1){
                    cout << "Best fit slot found at -- [" << slot << "]\n";
                    break;
                }
                cout << "No best fit slot found!\n";
                break;
            case 2:
                slot = firstFit(proc_size);
                if(slot != -1){
                    cout << "first fit slot found at -- [" << slot << "]\n";
                    break;
                }
                cout << "No first fit slot found!\n";
                break;
            case 3:
                slot = nextFit(proc_size);
                if(slot != -1){
                    cout << "Next fit slot found at -- [" << slot << "]\n";
                    break;
                }
                cout << "No next fit slot found!\n";
                break;
            case 4:
                cout << "-1 means no slot found\n";
                slot = bestFit(proc_size);
                cout << "Best fit slot = " << slot << endl;
                slot = firstFit(proc_size);
                cout << "First fit slot = " << slot << endl;
                slot = nextFit(proc_size);
                cout << "Next fit slot = " << slot << endl;
                break;
            case 5:
                cout << "Program exited\n";
                return EXIT_SUCCESS;
            default:
                cout << "Incorrect choice number\n";
        }
    }
    return 0;
}