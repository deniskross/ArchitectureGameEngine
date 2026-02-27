#pragma once

// Интерфейс адаптера рендеринга (паттерн Adapter)
// Позволяет абстрагироваться от конкретной графической библиотеки
class RenderAdapter {
public:
    virtual ~RenderAdapter() = default;
    
    // Инициализация рендерера
    virtual bool initialize(int width, int height, const char* title) = 0;
    
    // Освобождение ресурсов
    virtual void shutdown() = 0;
    
    // Проверка, открыто ли окно
    virtual bool isWindowOpen() const = 0;
    
    // Обработка событий окна
    virtual void pollEvents() = 0;
    
    // Начало кадра
    virtual void beginFrame() = 0;
    
    // Завершение кадра
    virtual void endFrame() = 0;
    
    // Очистка экрана
    virtual void clear(int r, int g, int b) = 0;
    
    // Отрисовка примитивов
    virtual void drawTriangle(float x, float y, float size, float rotation, 
                             int r, int g, int b) = 0;
    virtual void drawRectangle(float x, float y, float width, float height, 
                              int r, int g, int b) = 0;
    
    // Отрисовка текста
    virtual void drawText(const char* text, float x, float y, 
                         int r, int g, int b) = 0;
    
    // Отрисовка текста с размером шрифта
    virtual void drawText(const char* text, float x, float y, 
                         int r, int g, int b, int fontSize) = 0;
    
    // Отрисовка центрированного текста
    virtual void drawTextCentered(const char* text, float y, 
                                  int r, int g, int b, int fontSize) = 0;
};
