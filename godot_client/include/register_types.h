#ifndef GD_EXAMPLE_REGISTER_TYPES_H
#define GD_EXAMPLE_REGISTER_TYPES_H

#include <godot_cpp/core/class_db.hpp>

using namespace godot;

// These functions are called by Godot when the extension is loaded/unloaded
void initialize_godot_client_module(ModuleInitializationLevel p_level);
void uninitialize_godot_client_module(ModuleInitializationLevel p_level);

#endif // GD_EXAMPLE_REGISTER_TYPES_H