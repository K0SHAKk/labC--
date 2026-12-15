#pragma once
#include "Ball.hpp"
#include "Dust.hpp"
#include "Physics.h"
#include <vector>

class Painter;

// Владелец объектов сцены: загружает модель, обновляет её и вызывает рисование.
class World {
  public:
    World(const std::string& worldFilePath); // Загрузка границ и шаров из файла.
    void show(Painter& painter) const;      // Отрисовка текущего состояния.
    void update(double time);              // Продвижение симуляции на time секунд.

  private:
    // Границы мира заданы углами прямоугольника
    Point topLeft;
    Point bottomRight;
    // Объект физического движка
    Physics physics;
    // Контейнер с шарами
    std::vector<Ball> balls;
    // Временные частицы хранятся отдельно и не влияют на столкновения шаров.
    std::vector<Dust> dusts;
    // Длина отрезка времени, который не был
    // учтен при прошлой симуляции. См. реализацию update
    double restTime = 0.;
};
