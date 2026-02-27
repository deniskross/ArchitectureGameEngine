#include "Application.h"
#include "SFMLRenderAdapter.h"
#include "Logger.h"
#include <sstream>

Application::Application() 
    : m_isRunning(false), m_deltaTime(0.0f), m_fpsTimer(0.0f), m_frameCount(0) {
}

Application::~Application() {
    shutdown();
}

bool Application::initialize(int width, int height, const char* title) {
    Logger::getInstance().info("Initializing Application");
    Logger::getInstance().setLogToFile(true, "engine.log");
    
    // Создание адаптера рендеринга (используем SFML)
    m_renderer = std::make_unique<SFMLRenderAdapter>();
    
    if (!m_renderer->initialize(width, height, title)) {
        Logger::getInstance().error("Failed to initialize renderer");
        return false;
    }
    
    // Создание менеджера ввода
    m_inputManager = std::make_unique<InputManager>();
    
    // Установка начального состояния (загрузка)
    changeState(std::make_unique<LoadingState>());
    
    m_isRunning = true;
    m_lastFrameTime = std::chrono::high_resolution_clock::now();
    
    Logger::getInstance().info("Application initialized successfully");
    return true;
}

void Application::run() {
    Logger::getInstance().info("Starting main game loop");
    
    float loadingTimer = 0.0f;
    bool inMenu = false;
    
    while (m_isRunning && m_renderer->isWindowOpen()) {
        // Расчет deltaTime
        auto currentTime = std::chrono::high_resolution_clock::now();
        std::chrono::duration<float> elapsed = currentTime - m_lastFrameTime;
        m_deltaTime = elapsed.count();
        m_lastFrameTime = currentTime;
        
        // Ограничение deltaTime для стабильности
        if (m_deltaTime > 0.1f) {
            m_deltaTime = 0.1f;
        }
        
        // Подсчет FPS
        m_fpsTimer += m_deltaTime;
        m_frameCount++;
        
        if (m_fpsTimer >= 1.0f) {
            std::stringstream ss;
            ss << "FPS: " << m_frameCount << " | DeltaTime: " 
               << (m_deltaTime * 1000.0f) << "ms";
            Logger::getInstance().info(ss.str());
            
            m_fpsTimer = 0.0f;
            m_frameCount = 0;
        }
        
        // Автоматический переход из загрузки в меню
        if (dynamic_cast<LoadingState*>(m_currentState.get())) {
            loadingTimer += m_deltaTime;
            if (loadingTimer >= 2.0f) {
                changeState(std::make_unique<MenuState>());
                inMenu = true;
            }
        }
        
        processInput();
        update(m_deltaTime);
        render();
    }
    
    Logger::getInstance().info("Main game loop ended");
}

void Application::shutdown() {
    Logger::getInstance().info("Shutting down Application");
    
    if (m_currentState) {
        m_currentState->onExit();
        m_currentState.reset();
    }
    
    if (m_renderer) {
        m_renderer->shutdown();
        m_renderer.reset();
    }
    
    m_isRunning = false;
}

void Application::changeState(std::unique_ptr<GameState> newState) {
    if (m_currentState) {
        m_currentState->onExit();
    }
    
    m_currentState = std::move(newState);
    
    if (m_currentState) {
        m_currentState->onEnter();
    }
}

void Application::processInput() {
    m_renderer->pollEvents();
    
    // Обновление менеджера ввода
    auto sfmlAdapter = dynamic_cast<SFMLRenderAdapter*>(m_renderer.get());
    if (sfmlAdapter) {
        m_inputManager->update(sfmlAdapter->getWindow(), m_deltaTime);
    }
    
    // Обработка ввода текущим состоянием
    if (m_currentState) {
        m_currentState->handleInput(*m_inputManager);
    }
    
    // Глобальные переходы между состояниями
    if (dynamic_cast<MenuState*>(m_currentState.get())) {
        if (m_inputManager->isKeyPressed(InputManager::Key::Space)) {
            changeState(std::make_unique<GameplayState>());
        }
    }
    
    if (dynamic_cast<GameplayState*>(m_currentState.get())) {
        if (m_inputManager->isKeyPressed(InputManager::Key::Escape)) {
            changeState(std::make_unique<MenuState>());
        }
    }
}

void Application::update(float deltaTime) {
    if (m_currentState) {
        m_currentState->update(deltaTime);
    }
}

void Application::render() {
    m_renderer->beginFrame();
    
    if (m_currentState) {
        m_currentState->render(*m_renderer);
    }
    
    m_renderer->endFrame();
}