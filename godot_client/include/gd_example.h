#ifndef GD_EXAMPLE_H
#define GD_EXAMPLE_H

#include <godot_cpp/classes/node.hpp>

namespace godot {

class NetworkManager : public Node {
    GDCLASS(NetworkManager, Node)

public:
    NetworkManager();
    ~NetworkManager();
protected:
    static void _bind_methods();
};

}

#endif