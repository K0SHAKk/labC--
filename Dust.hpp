#pragma once

#include "Color.h"
#include "Painter.h"
#include "Point.h"
#include "Velocity.h"

// Одна визуальная частица. Не является Ball и не влияет на движение шаров.
class Dust {
  public:
    // Частица живёт ограниченное время и не участвует в физике шаров.
    Dust(const Point& center, const Velocity& velocity,
         const Color& color, double radius, double lifetime);

    // Методы доступа к положению и скорости частицы.
    void setCenter(const Point& center);
    Point getCenter() const;
    Velocity getVelocity() const;
    // Рисует круг через готовый графический интерфейс Painter.
    void draw(Painter& painter) const;
    // time — прошедшее время в секундах: переместить частицу и уменьшить lifetime.
    void update(double time);
    bool isAlive() const; // true, пока оставшееся время жизни больше нуля.

  private:
    Point center;       // Текущее положение частицы.
    Velocity velocity; // Постоянная скорость свободного разлёта.
    Color color;       // Цвет, полученный от столкнувшегося шара.
    double radius;     // Размер нарисованного кружка.
    double lifetime;   // Сколько секунд осталось до удаления частицы.
};
