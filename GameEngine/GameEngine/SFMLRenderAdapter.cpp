#include "SFMLRenderAdapter.h"
#include "Logger.h"
#include <cmath>

SFMLRenderAdapter::SFMLRenderAdapter() 
    : m_fontLoaded(false), m_boldFontLoaded(false), m_windowWidth(0), m_windowHeight(0) {}

SFMLRenderAdapter::~SFMLRenderAdapter() {
    shutdown();
}

bool SFMLRenderAdapter::initialize(int width, int height, const char* title) {
    Logger::getInstance().info("Initializing SFML Render Adapter");
    
    m_windowWidth = width;
    m_windowHeight = height;
    
    m_window = std::make_unique<sf::RenderWindow>(
        sf::VideoMode(width, height), title);
    
    if (!m_window) {
        Logger::getInstance().error("Failed to create SFML window");
        return false;
    }
    
    m_window->setFramerateLimit(60);
    
    // Загрузка обычного шрифта
    if (!m_font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        Logger::getInstance().warning("Failed to load arial font");
        m_fontLoaded = false;
    } else {
        m_fontLoaded = true;
    }
    
    // Загрузка дополнительного шрифта
    if (!m_boldFont.loadFromFile("C:/Windows/Fonts/arialbd.ttf")) {
        Logger::getInstance().warning("Failed to load bold font, using regular");
        m_boldFontLoaded = false;
    } else {
        m_boldFontLoaded = true;
        Logger::getInstance().info("Bold font loaded successfully");
    }
    
    Logger::getInstance().info("SFML Render Adapter initialized successfully");
    return true;
}

void SFMLRenderAdapter::shutdown() {
    if (m_window && m_window->isOpen()) {
        m_window->close();
        Logger::getInstance().info("SFML Render Adapter shut down");
    }
}

bool SFMLRenderAdapter::isWindowOpen() const {
    return m_window && m_window->isOpen();
}

void SFMLRenderAdapter::pollEvents() {
    if (!m_window) return;
    
    sf::Event event;
    while (m_window->pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            m_window->close();
        }
    }
}

void SFMLRenderAdapter::beginFrame() {
    // Начало кадра
}

void SFMLRenderAdapter::endFrame() {
    if (m_window) {
        m_window->display();
    }
}

void SFMLRenderAdapter::clear(int r, int g, int b) {
    if (m_window) {
        m_window->clear(sf::Color(r, g, b));
    }
}

void SFMLRenderAdapter::drawTriangle(float x, float y, float size, float rotation,
                                     int r, int g, int b) {
    if (!m_window) return;
    
    sf::CircleShape triangle(size, 3);
    triangle.setFillColor(sf::Color(r, g, b));
    triangle.setOrigin(size, size);
    triangle.setPosition(x, y);
    triangle.setRotation(rotation);
    
    m_window->draw(triangle);
}

void SFMLRenderAdapter::drawRectangle(float x, float y, float width, float height,
                                      int r, int g, int b) {
    if (!m_window) return;
    
    sf::RectangleShape rectangle(sf::Vector2f(width, height));
    rectangle.setFillColor(sf::Color(r, g, b));
    rectangle.setPosition(x, y);
    
    m_window->draw(rectangle);
}

void SFMLRenderAdapter::drawText(const char* text, float x, float y,
                                 int r, int g, int b) {
    if (!m_window || !m_fontLoaded) return;
    
    sf::Text sfText;
    sfText.setFont(m_font);
    sfText.setString(text);
    sfText.setCharacterSize(20);
    sfText.setFillColor(sf::Color(r, g, b));
    sfText.setPosition(x, y);
    
    m_window->draw(sfText);
}

void SFMLRenderAdapter::drawText(const char* text, float x, float y,
                                 int r, int g, int b, int fontSize) {
    if (!m_window || !m_fontLoaded) return;
    
    sf::Text sfText;
    sfText.setFont(m_boldFontLoaded ? m_boldFont : m_font);
    sfText.setString(text);
    sfText.setCharacterSize(fontSize);
    sfText.setFillColor(sf::Color(r, g, b));
    sfText.setPosition(x, y);
    
    m_window->draw(sfText);
}

void SFMLRenderAdapter::drawTextCentered(const char* text, float y,
                                         int r, int g, int b, int fontSize) {
    if (!m_window || !m_fontLoaded) return;
    
    sf::Text sfText;
    sfText.setFont(m_boldFontLoaded ? m_boldFont : m_font);
    sfText.setString(text);
    sfText.setCharacterSize(fontSize);
    sfText.setFillColor(sf::Color(r, g, b));
    
    // Получаем размеры текста для центрирования
    sf::FloatRect textBounds = sfText.getLocalBounds();
    float x = (m_windowWidth - textBounds.width) / 2.0f - textBounds.left;
    
    sfText.setPosition(x, y);
    m_window->draw(sfText);
}
