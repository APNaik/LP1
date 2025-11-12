#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <regex>

using namespace std;

int main(){

    ifstream infile("IC.txt");
    string line;
    ofstream outfile("MC.txt");
    while(getline(infile, line)){
        string opcode = line.substr(5, 2);
        if(opcode == "AD"){
            continue;
        }
        else if(opcode == "IS"){
            int LC = stoi(line.substr(0, 3));
            int num = stoi(line.substr(8, 1));
            int regNo = stoi(line.substr(12, 1));
            char sorl = line[17];
            int ind = stoi(line.substr(19, 1));
            string tableLine, addr;
            if(sorl == 'L'){
                ifstream litT("litT.txt");
                while(getline(litT, tableLine)){
                    if(tableLine[0] == (ind + '0')){
                        addr = tableLine.substr(7, 3);
                    }
                }
                litT.close();
            }
            else if(sorl == 'S'){
                ifstream symT("symT.txt");
                while(getline(symT, tableLine)){
                    if(tableLine[0] == (ind + '0')){
                        addr = tableLine.substr(4, 3);
                    }
                }
                symT.close();
            }
            outfile << LC << " + 0" << num << " 0" << regNo << " " << addr << "\n";
        }
    }
    infile.close();
    outfile.close();
    return 0;
}