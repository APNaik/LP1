#include <iostream>
#include <algorithm>
#include <vector>
#include <map>
#include <fstream>
#include <sstream>
#include <regex>

using namespace std;

// <mnemonic, class, number>
map<string, pair<string, int>> MOT = {
    {"STOP", {"IS", 0}},
    {"ADD", {"IS", 1}},
    {"SUB", {"IS", 2}},
    {"MULT", {"IS", 3}},
    {"MOVER", {"IS", 4}},
    {"MOVEM", {"IS", 5}},
    {"COMP", {"IS", 6}},
    {"BC", {"IS", 7}},
    {"DIV", {"IS", 8}},
    {"READ", {"IS", 9}},
    {"PRINT", {"IS", 10}},
    {"START", {"AD", 1}},
    {"END", {"AD", 2}},
    {"ORIGIN", {"AD", 3}},
    {"EQU", {"AD", 4}},
    {"LTORG", {"AD", 5}},
    {"DS", {"DL", 1}},
    {"DC", {"DL", 2}},
};

bool isAD(string token){
    if(MOT[token].first == "AD") return true;
    return false;
}

bool isIS(string token){
    if(MOT[token].first == "IS") return true;
    return false;
}

bool isDL(string token){
    if(MOT[token].first == "DL") return true;
    return false;
}

vector<string> parseLine(string fileLine){
    string line = fileLine;
    for(char &c:line) if(c == '\t') c = ' ';

    regex sep("\\s{4,}");
    sregex_token_iterator it(line.begin(), line.end(), sep, -1);
    sregex_token_iterator end;

    vector<string> tokens;

    for(; it != end; it++){
        string tok = it->str();
        size_t start = tok.find_first_not_of(" \r\n");
        size_t finish = tok.find_last_not_of(" \r\n");
        if(start == string::npos) tok = "";
        else tok = tok.substr(start, finish-start+1);
        tokens.push_back(tok);
    }
    while(tokens.size() < 4) tokens.push_back("");
    if (tokens.size() > 4) tokens.resize(4);
    return tokens;
}

string handleLTORG(vector<string> line){
    
}

string handleORIGIN(vector<string> line){

}

void generateIC(vector<vector<string>> table){
    int LC = 0;
    ofstream outfile("IC.txt");
    vector<pair<string, int>> symT;
    vector<pair<string, int>> litT;
    int litC = 0, symC = 0;
    for(auto line:table){
        if(line[1] == "START"){
            LC = stoi(line[2]);
            outfile << "--- (AD,1) (C," << LC << ")\n";
            continue;
        }
        if(isAD(line[1])){
            if(line[1] == "LTORG"){
                // outfile << handleLTORG(line);
            }
            else if(line[1] == "ORIGIN"){
                // outfile << handleORIGIN(line);
            }
            else if(line[1] == "END"){
                outfile.close();
                exit(EXIT_SUCCESS);
            }
        }
        else if(isIS(line[1])){
            if(!line[3].empty()){
                if(line[3].substr(0, 1) == "="){
                    litT.push_back({line[3], -1});
                    int c = 0;
                    if(line[2] == "AREG,") c = 1;
                    else if(line[2] == "BREG,") c = 2;
                    else if(line[2] == "CREG,") c = 3;

                    outfile << LC << " (" << MOT[line[1]].first << "," << MOT[line[1]].second << ") (" << c << "), " << "(L," << litC << ")\n";
                    litC++;
                    LC++;
                }
                else{
                    symT.push_back({line[3], -1});
                    int c;
                    if(line[2] == "AREG,") c = 1;
                    else if(line[2] == "BREG,") c = 2;
                    else if(line[2] == "CREG,") c = 3;

                    outfile << LC << " (" << MOT[line[1]].first << "," << MOT[line[1]].second << ") (" << c << "), " << "(S," << symC << ")\n";
                    symC++;
                    LC++;
                }
            }
            else{
                LC++;
            }
        }
        else if(isDL(line[1])){

        }
    }
    outfile.close();
}

int main(){
    ifstream infile("assembly.txt");
    vector<vector<string>> table;
    string line;
    while(getline(infile, line)){
        table.push_back(parseLine(line));
    }
    cout << "-----------Token wise splitting-----------\n";
    for (auto &i : table) {
        for (auto &j : i) {
            cout << "[" << j << "] ";
        }
        cout << endl;
    }
    generateIC(table);
    return 0;
}