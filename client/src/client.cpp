#include "client.h"

#include <iostream>
#include <cstring>
#include "snl.h"

int test() {
    std::cout << "[C++] Starting UDP Socket..." << std::endl;

    // Create the socket (Bind to port 8080)
    // In a real game, client might bind to "0.0.0.0:0" to get a random port
    GameSocket* sock = net_socket_create("0.0.0.0:0");
    
    if (!sock) {
        std::cerr << "Failed to bind socket!" << std::endl;
        return -1;
    }

    std::cout << "[C++] Socket bound" << std::endl;

    // Send a "Hello" packet to the server
    const char* target = "127.0.0.1:8080";
    const char* msg = "Hello from C++!";
    net_socket_send(sock, target, (const uint8_t*)msg, strlen(msg));

    // Cleanup
    std::cout << "\n[C++] Destroying socket." << std::endl;
    net_socket_destroy(sock);

    return 0;
}