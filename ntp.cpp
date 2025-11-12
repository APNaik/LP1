#include <iostream>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <ctime>
#include <cstring>

using namespace std;

double unixTime(const unsigned char *bytes) {
    uint32_t seconds, fraction;
    memcpy(&seconds, bytes, 4);
    memcpy(&fraction, bytes + 4, 4);
    seconds = ntohl(seconds);
    fraction = ntohl(fraction);

    const double NTP_DELTA = 2208988800.0; // seconds between 1900 and 1970
    double unix_time = (double)seconds - NTP_DELTA + (double)fraction / 4294967296.0;
    return unix_time;
}

double offset(double t1, double t2, double t3, double t4){
  return (difftime(t2, t1) + difftime(t3, t4)) / 2.0;
}

int main(){
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(123);
    inet_pton(AF_INET, "129.6.15.28", &addr.sin_addr);
    
    int sock = socket(AF_INET, SOCK_DGRAM, 17);
    if(sock <= 0) perror("Socket initialization failed");
    unsigned char packet[48] = {0};
    packet[0] = 0x1B;
    time_t T1 = time(nullptr);
    sendto(sock, (char *)packet, sizeof(packet), 0, (sockaddr *)&addr, sizeof(addr));
    
    sockaddr_in srcAddr {};
    socklen_t addrLen = sizeof(srcAddr);
    int bytes = recvfrom(sock, (char *)packet, sizeof(packet), 0,
                     (sockaddr *)&srcAddr, &addrLen);
    if (bytes < 0) {
        perror("recvfrom failed");
        return 1;
    }

    cout << "Received " << bytes << " bytes\n";
    time_t T4 = time(nullptr);
    
    // unsigned long T2 = (unsigned long)packet[32] << 24 |
    //                    (unsigned long)packet[33] << 16 |
    //                    (unsigned long)packet[34] << 8 |
    //                    (unsigned long)packet[35];
    // unsigned long T3 = (unsigned long)packet[40] << 24 |
    //                    (unsigned long)packet[41] << 16 |
    //                    (unsigned long)packet[42] << 8 |
    //                    (unsigned long)packet[43];
    
    // T2 = unixTime(T2);
    // T3 = unixTime(T3);
    double T2 = unixTime(&packet[32]);
    double T3 = unixTime(&packet[40]);

    double off = offset((double)T1, T2, T3, (double)T4);
    
    time_t t1_sec = T1;
    time_t t2_sec = (time_t)T2;
    time_t t3_sec = (time_t)T3;
    time_t t4_sec = T4;

    cout << "T1 client send = " << ctime(&t1_sec);
    cout << "T2 server receive = " << ctime(&t2_sec);
    cout << "T3 server send    = " << ctime(&t3_sec);
    cout << "T4 client receive = " << ctime(&t4_sec) << endl;
    cout.setf(ios::fixed);
    cout.precision(6);
    cout << "Offset = " << off * 1000 << " ms" << endl;
    return 0;
}