#include "app/application.h"
#include <iostream>

int main(int argc, char* argv[]) {
    Application app(1280, 720, "3D Model Viewer");

    if (!app.initialize()) {
        std::cerr << "Failed to initialize application" << std::endl;
        return -1;
    }

    if (argc > 1) {
        // Load model from command line argument
        // app.loadModel(argv[1]);
    }

    app.run();

    return 0;
}