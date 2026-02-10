#include "gd_example.h"
#include "client.h"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

NetworkManager::NetworkManager() {
   test();
}

NetworkManager::~NetworkManager() {
    
}

void NetworkManager::_bind_methods(){
    
}