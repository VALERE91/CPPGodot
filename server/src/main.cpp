#include <iostream>
#include <thread>
#include <chrono>
#include <cstring>
#include "snl.h"

#include <entt/entt.hpp>

struct position {
    float x;
    float y;
};

struct velocity {
    float dx;
    float dy;
};

void update(entt::registry &registry) {
    auto view = registry.view<const position, velocity>();

    // use a callback
    view.each([](const auto &pos, auto &vel) { /* ... */ });

    // use an extended callback
    view.each([](const auto entity, const auto &pos, auto &vel) { /* ... */ });

    // use a range-for
    for(auto [entity, pos, vel]: view.each()) {
        // ...
    }

    // use forward iterators and get only the components of interest
    for(auto entity: view) {
        auto &vel = view.get<velocity>(entity);
        // ...
    }
}

int main() {
    entt::registry registry;

    for(auto i = 0u; i < 10u; ++i) {
        const auto entity = registry.create();
        registry.emplace<position>(entity, i * 1.f, i * 1.f);
        if(i % 2 == 0) { registry.emplace<velocity>(entity, i * .1f, i * .1f); }
    }

    update(registry);
    
    std::cout << "[C++] Starting UDP Socket..." << std::endl;

    // Create the socket (Bind to port 8080)
    GameSocket* sock = net_socket_create("127.0.0.1:8080");
    
    if (!sock) {
        std::cerr << "Failed to bind socket!" << std::endl;
        return -1;
    }

    std::cout << "[C++] Socket bound to 127.0.0.1:8080" << std::endl;

    // The Game Loop
    char sender_buf[64];
    uint8_t data_buf[1024];

    while(true) {
        // Poll for data
        int bytes = net_socket_poll(sock, data_buf, 1024, sender_buf, 64);

        if (bytes > 0) {
            // Null-terminate manually just to be safe for printing
            data_buf[bytes] = '\0'; 
            std::cout << "[C++] Received " << bytes << " bytes from " << sender_buf 
                      << ": " << (char*)data_buf << std::endl;
        } else {
            std::cout << "." << std::flush;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }

    // Cleanup
    std::cout << "\n[C++] Destroying socket." << std::endl;
    net_socket_destroy(sock);

    return 0;
}