#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <nlohmann/json.hpp>
#define PORT 2137

using json = nlohmann::json;

int serverSocket;
char buf[1024] = {0};
sockaddr_in clientAddress{};

std::string receivePacket(){
    socklen_t clientAddressLength = sizeof(clientAddress);
    ssize_t bytesRecieved = recvfrom(serverSocket, buf, 1024, 0, (sockaddr*)&clientAddressLength, &clientAddressLength);

    if(bytesRecieved == -1){
        std::cerr << "Recieving failed.\n";
        close(serverSocket);
        std::exit(1);
    }

    std::string message;

    for(size_t i = 0; i < bytesRecieved; i++){
        message.push_back(buf[i]);
    }
    return message;
}

int main(){
    serverSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if(serverSocket == -1){
        std::cerr << "Failed to create socket.\n";
        return 1;
    }

    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    std::cout << "Successfully created and configured a socket on port " << PORT << '\n';

    if(bind(serverSocket, (sockaddr*)&serverAddress, sizeof(serverAddress)) == -1){
        std::cerr << "Bind failed\n";
        close(serverSocket);
        return 1;
    }

    std::cout << "Waiting for packets...\n";

    std::cout << receivePacket() << '\n';

    close(serverSocket);
    return 0;
}
