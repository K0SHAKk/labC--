#pragma once

#include "Shape.hpp"

// Прямоугольник — ещё один конкретный графический примитив.
class Rectangle : public Shape {
public:
    // Собственная реализация общего интерфейса; геометрия для макета не нужна.
    std::string description() const override;
};
