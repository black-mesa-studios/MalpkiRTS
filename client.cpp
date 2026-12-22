#include <iostream>
#include <raylib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <string>
#include <thread>

#define PORT 44589

Color bgColor = BLACK;
const char *title = "MalpkiRTS";

int clientSocket;
char buf[1024] = {0};
sockaddr_in serverAddress{};

void sendPacket(const std::string &packet){
    ssize_t bytesSent = sendto(clientSocket, packet.data(), packet.size(), 0, (sockaddr*)&serverAddress, sizeof(serverAddress));
    if(bytesSent == -1){
        std::cerr << "Sending failed.\n";
        close(clientSocket);
        std::exit(1);
    }
}

void raylib() {
    SetTraceLogLevel(LOG_NONE);
    SetConfigFlags(FLAG_FULLSCREEN_MODE);
    InitWindow(1920, 1080, title);
    SetTargetFPS(60);

    while(!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(bgColor);

        EndDrawing();
    }

    CloseWindow();
}

void manage_packets() {

}

int main() {
    clientSocket = socket(AF_INET, SOCK_DGRAM, 0);

    if(clientSocket == -1){
        std::cerr << "Failed to create socket.\n";
        return 1;
    }

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    if(inet_pton(AF_INET, "147.185.221.220", &serverAddress.sin_addr) != 1){
        std::cerr << "Failed to convert the server address via inet_pton()\n";
        close(clientSocket);
        return 1;
    }

    std::thread t1(raylib);
    std::thread t2(manage_packets);

    t1.join();
    t2.join();
    return 0;
}
