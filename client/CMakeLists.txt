# Create the client library
add_library(Client STATIC
    src/client.cpp
)

# Link Everything Together
target_link_libraries(Client 
    PUBLIC
    snl            # The network library
)

target_include_directories(Client PUBLIC include)