#include "register_types.h"

#include "gd_example.h" 

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>

using namespace godot;

// Called during the initialization phase
void initialize_godot_client_module(ModuleInitializationLevel p_level) {
    // We only want to register our classes at the SCENE level, 
    // which is where most gameplay nodes exist.
    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
        return;
    }

    // Register the NetworkManager class
    ClassDB::register_class<NetworkManager>();
}

// Called when the module is unloaded
void uninitialize_godot_client_module(ModuleInitializationLevel p_level) {
    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
        return;
    }
    // Cleanup code goes here if needed
}

// --- The GDExtension Entry Point ---
// This is the C-compatible function that Godot's loader actually calls.
extern "C" {
    // Initialization function
    GDExtensionBool GDE_EXPORT godot_client_library_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, const GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization) {
        
        // Initialize the GDExtension binding with Godot's pointers
        godot::GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);

        // Tell Godot which functions to call for init and deinit
        init_obj.register_initializer(initialize_godot_client_module);
        init_obj.register_terminator(uninitialize_godot_client_module);
        
        // Set the minimum initialization level (usually SCENE for gameplay classes)
        init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

        return init_obj.init();
    }
}