#pragma once
#include "Ball.hpp"
#include "Dust.hpp"
#include <vector>

// Физический движок: перемещение шаров, отражения от стен и обработка пар.
// Контейнеры передаются по ссылке (&), поэтому меняются настоящие объекты World.
class Physics {
  public:
    Physics(double timePerTick = 0.001); // Длительность одного шага в секундах.
    // Запоминает прямоугольник, внутри которого отражаются collidable-шары.
    void setWorldBox(const Point& topLeft, const Point& bottomRight);
    // Выполняет ticks шагов. При столкновениях добавляет частицы в dusts.
    void update(std::vector<Ball>& balls, std::vector<Dust>& dusts,
                size_t ticks) const;

  private:
    // Проверяет каждую уникальную пару шаров на пересечение.
    void collideBalls(std::vector<Ball>& balls, std::vector<Dust>& dusts) const;
    // Меняет знак компоненты скорости при выходе за соответствующую стену.
    void collideWithBox(std::vector<Ball>& balls) const;
    void move(std::vector<Ball>& balls) const; // Положение += скорость * шаг времени.
    // Меняет скорости двух пересекающихся шаров и создаёт визуальные частицы.
    void processCollision(Ball& a, Ball& b, double distanceBetweenCenters2,
                          std::vector<Dust>& dusts) const;

  private:
    Point topLeft;
    Point bottomRight;
    double timePerTick;
};
