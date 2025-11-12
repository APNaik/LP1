#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>

/*
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>
*/
#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main(){
    WSADATA w;
    int res = WSAStartup(MAKEWORD(2,2), &w);
    if(res < 0){
        cerr << "WSAStartup failed" << endl;
    }

    sockaddr_in serverAddr{};
    char buffer[1024];
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8000);
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if(sock < 0){
        cerr << "Socket creation failed" << endl;
    }
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    // if(inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr) <= 0){
    //     cerr << "Invalid address" << endl;
    // }

    if(serverAddr.sin_addr.s_addr == INADDR_NONE){
        cerr << "Invalid IP address" << endl;
    }

    int connection = connect(sock, (sockaddr *)&serverAddr, sizeof(serverAddr));
    if(connection < 0){
        cerr << "Connection failed" << endl;
        exit(EXIT_FAILURE);
    }

    cout << "Connected to the server: Type exit to exit " << endl;
    while(true){
        string msg;
        cout << "> ";
        getline(cin, msg);
        if(msg=="exit") break;
        send(sock, msg.c_str(), msg.size(), 0);
        memset(buffer, 0, 1024);
        int val = recv(sock, buffer, 1024, 0);
        if(val > 0){
            cout << "Server > " << buffer << endl;
        }
        else{
            cerr << "Server disconnected" << endl;
        }
    }
    closesocket(sock);
    WSACleanup();
    return 0;
}