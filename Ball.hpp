#pragma once
#include "Painter.h"
#include "Point.h"
#include "Velocity.h"

// Физический шар: хранит состояние, а расчёты движения выполняет Physics.
class Ball {
public:
    // Все начальные свойства задаются при создании. Без пятого аргумента
    // шар участвует в столкновениях (значение по умолчанию true).
    Ball(const Point& center, const Velocity& velocity,
         const Color& color, double radius, bool isCollidable = true);

    void setVelocity(const Velocity& velocity);
    Velocity getVelocity() const;
    void draw(Painter& painter) const;
    void setCenter(const Point& center);
    Point getCenter() const;
    double getRadius() const;
    double getMass() const;
    bool isCollidable() const;
    Color getColor() const;

private:
    // Состояние и постоянные свойства одного шара.
    Point center;       // Текущие координаты центра (x, y).
    Velocity velocity; // Скорость: перемещение за единицу времени.
    Color color;       // Цвет заливки круга при отрисовке.
    double radius;     // Радиус; после создания не изменяется через интерфейс.
    bool collidable;   // false отключает столкновения и с шарами, и со стенами.
};
