#pragma once

#include "Shape.hpp"

// Круг — один из конкретных графических примитивов.
class Circle : public Shape {
public:
    // override проверяет совпадение сигнатуры с виртуальным методом Shape.
    std::string description() const override;
};
