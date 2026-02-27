#pragma once

#include "RenderAdapter.h"
#include <SFML/Graphics.hpp>
#include <memory>

// Реализация адаптера для SFML
class SFMLRenderAdapter : public RenderAdapter {
public:
    SFMLRenderAdapter();
    ~SFMLRenderAdapter() override;
    
    bool initialize(int width, int height, const char* title) override;
    void shutdown() override;
    bool isWindowOpen() const override;
    void pollEvents() override;
    void beginFrame() override;
    void endFrame() override;
    void clear(int r, int g, int b) override;
    void drawTriangle(float x, float y, float size, float rotation, 
                     int r, int g, int b) override;
    void drawRectangle(float x, float y, float width, float height, 
                      int r, int g, int b) override;
    void drawText(const char* text, float x, float y, 
                 int r, int g, int b) override;
    void drawText(const char* text, float x, float y, 
                 int r, int g, int b, int fontSize) override;
    void drawTextCentered(const char* text, float y, 
                         int r, int g, int b, int fontSize) override;
    
    sf::RenderWindow* getWindow() { return m_window.get(); }

private:
    std::unique_ptr<sf::RenderWindow> m_window;
    sf::Font m_font;
    sf::Font m_boldFont;
    bool m_fontLoaded;
    bool m_boldFontLoaded;
    int m_windowWidth;
    int m_windowHeight;
};
