#pragma once

#include <memory>

class Application;
class RenderAdapter;
class InputManager;

// Базовый класс для всех состояний игры (паттерн State)
class GameState {
public:
    virtual ~GameState() = default;
    
    virtual void onEnter() = 0;
    virtual void onExit() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render(RenderAdapter& renderer) = 0;
    virtual void handleInput(InputManager& input) = 0;
};

// Состояние загрузки
class LoadingState : public GameState {
public:
    void onEnter() override;
    void onExit() override;
    void update(float deltaTime) override;
    void render(RenderAdapter& renderer) override;
    void handleInput(InputManager& input) override;

private:
    float m_loadingTime = 0.0f;
};

// Состояние главного меню
class MenuState : public GameState {
public:
    void onEnter() override;
    void onExit() override;
    void update(float deltaTime) override;
    void render(RenderAdapter& renderer) override;
    void handleInput(InputManager& input) override;
};

// Состояние игрового процесса
class GameplayState : public GameState {
public:
    void onEnter() override;
    void onExit() override;
    void update(float deltaTime) override;
    void render(RenderAdapter& renderer) override;
    void handleInput(InputManager& input) override;

private:
    float m_objectX = 400.0f;
    float m_objectY = 300.0f;
    float m_objectScale = 1.0f;
    float m_objectRotation = 0.0f;
    float m_moveSpeed = 200.0f;
    float m_scaleSpeed = 1.0f;
    float m_rotationSpeed = 180.0f;
};
