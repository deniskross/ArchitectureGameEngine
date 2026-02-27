#pragma once

#include <memory>
#include <chrono>
#include "RenderAdapter.h"
#include "GameState.h"
#include "InputManager.h"

// Главный класс приложения, управляющий жизненным циклом движка
class Application {
public:
    Application();
    ~Application();
    
    // Инициализация приложения
    bool initialize(int width, int height, const char* title);
    
    // Запуск главного игрового цикла
    void run();
    
    // Завершение работы приложения
    void shutdown();
    
    // Смена состояния игры
    void changeState(std::unique_ptr<GameState> newState);

private:
    void processInput();
    void update(float deltaTime);
    void render();
    
    std::unique_ptr<RenderAdapter> m_renderer;
    std::unique_ptr<GameState> m_currentState;
    std::unique_ptr<InputManager> m_inputManager;
    
    bool m_isRunning;
    
    // Для расчета deltaTime
    std::chrono::high_resolution_clock::time_point m_lastFrameTime;
    float m_deltaTime;
    float m_fpsTimer;
    int m_frameCount;
};
