#include "Server.h"
#include <iostream>

int main() {
    Server server(9000, 9001);
    if (!server.start()) {
        std::cerr << "Server failed to start" << std::endl;
        return 1;
    }

    std::cout << "Press Enter to stop server..." << std::endl;
    std::cin.get();

    server.stop();
    return 0;
}
