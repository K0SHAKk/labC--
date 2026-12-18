#pragma once

#include "Shape.hpp"

// Круг — один из конкретных графических примитивов.
class Circle : public Shape {
public:
    std::string description() const override;
};
