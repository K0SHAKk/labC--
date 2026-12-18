#pragma once

#include <string>

// Общий интерфейс для всех фигур.
class Shape {
public:
    // Нужен для правильного удаления фигур через Shape*.
    virtual ~Shape() = default;

    // Каждая фигура возвращает своё название.
    virtual std::string description() const = 0;
};
