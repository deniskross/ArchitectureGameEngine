#pragma once

#include <SFML/Graphics.hpp>

// Менеджер ввода для обработки клавиатуры и мыши
class InputManager {
public:
    enum class Key {
        Up, Down, Left, Right,
        Space, Escape,
        W, A, S, D
    };
    
    enum class MouseButton {
        Left, Right, Middle
    };
    
    InputManager();
    
    void update(sf::RenderWindow* window, float deltaTime);
    
    bool isKeyPressed(Key key) const;
    bool isKeyJustPressed(Key key) const;
    
    bool isMouseButtonPressed(MouseButton button) const;
    bool isMouseButtonJustPressed(MouseButton button) const;
    
    float getMouseX() const { return m_mouseX; }
    float getMouseY() const { return m_mouseY; }
    float getDeltaTime() const { return m_deltaTime; }

private:
    sf::Keyboard::Key toSFMLKey(Key key) const;
    sf::Mouse::Button toSFMLButton(MouseButton button) const;
    
    sf::RenderWindow* m_window;
    float m_mouseX;
    float m_mouseY;
    float m_deltaTime;
};
