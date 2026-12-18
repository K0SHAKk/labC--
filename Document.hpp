#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "Shape.hpp"

// Модель документа: владеет фигурами и хранит их.
class Document {
public:
    // Удалить все фигуры.
    void clear();
    // Добавить фигуру в документ.
    void addShape(std::unique_ptr<Shape> shape);
    // Удалить фигуру по индексу.
    bool removeShape(std::size_t index);
    // Получить список фигур для чтения.
    const std::vector<std::unique_ptr<Shape>>& shapes() const;

private:
    // Документ владеет фигурами через unique_ptr.
    std::vector<std::unique_ptr<Shape>> shapes_;
};
