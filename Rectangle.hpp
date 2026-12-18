#pragma once

#include "Shape.hpp"

// Прямоугольник — ещё один конкретный графический примитив.
class Rectangle : public Shape {
public:
    std::string description() const override;
};
