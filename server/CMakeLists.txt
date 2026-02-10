add_executable(Server src/main.cpp)

target_link_libraries(Server PRIVATE snl)
target_include_directories(Server PRIVATE include)