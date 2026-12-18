#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "Shape.hpp"

// Модель документа: владеет фигурами и хранит их.
class Document {
public:
    void clear();
    void addShape(std::unique_ptr<Shape> shape);
    bool removeShape(std::size_t index);
    const std::vector<std::unique_ptr<Shape>>& shapes() const;

private:
    std::vector<std::unique_ptr<Shape>> shapes_;
};
