#include "GameState.h"
#include "Logger.h"
#include "RenderAdapter.h"
#include "InputManager.h"

// LoadingState
void LoadingState::onEnter() {
    Logger::getInstance().info("Entering Loading State");
    m_loadingTime = 0.0f;
}

void LoadingState::onExit() {
    Logger::getInstance().info("Exiting Loading State");
}

void LoadingState::update(float deltaTime) {
    m_loadingTime += deltaTime;
}

void LoadingState::render(RenderAdapter& renderer) {
    renderer.clear(20, 40, 20);
    renderer.drawTextCentered("Loading...", 280.0f, 150, 255, 150, 36);
}

void LoadingState::handleInput(InputManager& input) {
    // Загрузка не обрабатывает ввод
}

// MenuState
void MenuState::onEnter() {
    Logger::getInstance().info("Entering Menu State");
}

void MenuState::onExit() {
    Logger::getInstance().info("Exiting Menu State");
}

void MenuState::update(float deltaTime) {
    // Логика меню
}

void MenuState::render(RenderAdapter& renderer) {
    renderer.clear(15, 50, 30);
    renderer.drawTextCentered("Main Menu", 220.0f, 100, 255, 150, 48);\
    renderer.drawTextCentered("Press SPACE to start", 300.0f, 80, 200, 120, 28);
}

void MenuState::handleInput(InputManager& input) {
    // Переход в игру по нажатию пробела обрабатывается в Application
}

// GameplayState
void GameplayState::onEnter() {
    Logger::getInstance().info("Entering Gameplay State");
}

void GameplayState::onExit() {
    Logger::getInstance().info("Exiting Gameplay State");
}

void GameplayState::update(float deltaTime) {
    // Обновление логики игры
}

void GameplayState::render(RenderAdapter& renderer) {
    renderer.clear(10, 30, 20);
    
    // Отрисовка тестового треугольника с трансформациями
    renderer.drawTriangle(m_objectX, m_objectY, 50.0f * m_objectScale, 
                         m_objectRotation, 50, 255, 100);
    
    // Инструкции по управлению
    renderer.drawText("Arrow keys - move", 10.0f, 10.0f, 150, 255, 150, 18);
    renderer.drawText("Left Mouse - scale", 10.0f, 35.0f, 150, 255, 150, 18);
    renderer.drawText("Right Mouse - rotate", 10.0f, 60.0f, 150, 255, 150, 18);
    renderer.drawText("ESC - back to menu", 10.0f, 85.0f, 150, 255, 150, 18);
}

void GameplayState::handleInput(InputManager& input) {
    float deltaTime = input.getDeltaTime();
    
    // Движение стрелками
    if (input.isKeyPressed(InputManager::Key::Up)) {
        m_objectY -= m_moveSpeed * deltaTime;
    }
    if (input.isKeyPressed(InputManager::Key::Down)) {
        m_objectY += m_moveSpeed * deltaTime;
    }
    if (input.isKeyPressed(InputManager::Key::Left)) {
        m_objectX -= m_moveSpeed * deltaTime;
    }
    if (input.isKeyPressed(InputManager::Key::Right)) {
        m_objectX += m_moveSpeed * deltaTime;
    }
    
    // Масштабирование левой кнопкой мыши
    if (input.isMouseButtonPressed(InputManager::MouseButton::Left)) {
        m_objectScale += m_scaleSpeed * deltaTime;
        if (m_objectScale > 3.0f) m_objectScale = 3.0f;
    }
    
    // Вращение правой кнопкой мыши
    if (input.isMouseButtonPressed(InputManager::MouseButton::Right)) {
        m_objectRotation += m_rotationSpeed * deltaTime;
        if (m_objectRotation >= 360.0f) m_objectRotation -= 360.0f;
    }
    
    // Сброс масштаба средней кнопкой
    if (input.isMouseButtonPressed(InputManager::MouseButton::Middle)) {
        m_objectScale = 1.0f;
        m_objectRotation = 0.0f;
    }
}