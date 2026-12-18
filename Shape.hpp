#pragma once

#include <string>

// Общий интерфейс всех графических примитивов.
class Shape {
public:
    // Позволяет безопасно удалять наследников через указатель на Shape.
    virtual ~Shape() = default;

    // Каждая конкретная фигура предоставляет собственное описание.
    virtual std::string description() const = 0;
};
