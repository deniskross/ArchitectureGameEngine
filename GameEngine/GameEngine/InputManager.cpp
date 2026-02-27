#include "InputManager.h"

InputManager::InputManager() 
    : m_window(nullptr), m_mouseX(0.0f), m_mouseY(0.0f), m_deltaTime(0.0f) {
}

void InputManager::update(sf::RenderWindow* window, float deltaTime) {
    m_window = window;
    m_deltaTime = deltaTime;
    
    if (m_window) {
        sf::Vector2i mousePos = sf::Mouse::getPosition(*m_window);
        m_mouseX = static_cast<float>(mousePos.x);
        m_mouseY = static_cast<float>(mousePos.y);
    }
}

bool InputManager::isKeyPressed(Key key) const {
    return sf::Keyboard::isKeyPressed(toSFMLKey(key));
}

bool InputManager::isKeyJustPressed(Key key) const {
    return isKeyPressed(key);
}

bool InputManager::isMouseButtonPressed(MouseButton button) const {
    return sf::Mouse::isButtonPressed(toSFMLButton(button));
}

bool InputManager::isMouseButtonJustPressed(MouseButton button) const {
    return isMouseButtonPressed(button);
}

sf::Keyboard::Key InputManager::toSFMLKey(Key key) const {
    switch (key) {
        case Key::Up: return sf::Keyboard::Up;
        case Key::Down: return sf::Keyboard::Down;
        case Key::Left: return sf::Keyboard::Left;
        case Key::Right: return sf::Keyboard::Right;
        case Key::Space: return sf::Keyboard::Space;
        case Key::Escape: return sf::Keyboard::Escape;
        case Key::W: return sf::Keyboard::W;
        case Key::A: return sf::Keyboard::A;
        case Key::S: return sf::Keyboard::S;
        case Key::D: return sf::Keyboard::D;
        default: return sf::Keyboard::Unknown;
    }
}

sf::Mouse::Button InputManager::toSFMLButton(MouseButton button) const {
    switch (button) {
        case MouseButton::Left: return sf::Mouse::Left;
        case MouseButton::Right: return sf::Mouse::Right;
        case MouseButton::Middle: return sf::Mouse::Middle;
        default: return sf::Mouse::Left;
    }
}
