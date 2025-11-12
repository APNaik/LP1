#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <thread>
#include <vector>

#pragma comment(lib, "ws2_32.lib")
using namespace std;
/*
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>
*/

void handleClient(int clientSocket){
    char buffer[1024];
    int bytes_read;

    while((bytes_read = recv(clientSocket, buffer, 1024, 0)) > 0){
        buffer[bytes_read] = '\0';
        cout << "Client: " << buffer << endl;
        send(clientSocket, buffer, 1024, 0);
    }
    closesocket(clientSocket);
}

int main(){
    WSADATA w;
    int res = WSAStartup(MAKEWORD(2, 2), &w);

    if(res < 0){
        cerr << "WSAStartup failed" << endl;
        return 1;
    }

    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in serverAddr {};
    if (serverSocket <= 0){
        cerr << "Socket creation failed" << endl;
        WSACleanup();
        exit(EXIT_FAILURE);
    }
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(8000);
    serverAddr.sin_family = AF_INET;

    int bound = bind(serverSocket, (sockaddr *)&serverAddr, sizeof(serverAddr));
    if(bound < 0) {
        cerr << "Binding failed" << endl;
    }

    int listening = listen(serverSocket, 5);

    if(listening < 0) {
        cerr << "Listen failed" << endl;
    }
    cout << "Server listening on port 8000" << endl;

    // vector<thread> threads;
    while(1){
        sockaddr_in clientAddr{};
        int clientLen = sizeof(clientAddr);

        int clientSocket = accept(serverSocket, (sockaddr *)&clientAddr, &clientLen);
        if(clientSocket < 0){
            cerr << "Client connection failed" << endl;
        }
        handleClient(clientSocket);
        // threads.emplace_back(handle_client, clientSocket);
        // threads.back().detach();
    }
    closesocket(serverSocket);
    WSACleanup();
    return 0;
}