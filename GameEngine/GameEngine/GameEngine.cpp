// GameEngine.cpp : Defines the entry point for the application.
//

#include "Application.h"
#include "Logger.h"

int main() {
    Logger::getInstance().info("=== Game Engine Starting ===");
    
    Application app;
    
    if (!app.initialize(800, 600, "Game Engine - Practice Task 1")) {
        Logger::getInstance().error("Failed to initialize application");
        return -1;
    }
    
    app.run();
    app.shutdown();
    
    Logger::getInstance().info("=== Game Engine Terminated ===");
    return 0;
}
