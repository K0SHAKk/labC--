#include "Physics.h"
#include <cmath>

double dot(const Point& lhs, const Point& rhs) {
    // Скалярное произведение нужно для расчёта скоростей после удара.
    return lhs.x * rhs.x + lhs.y * rhs.y;
}

Physics::Physics(double timePerTick) : timePerTick{timePerTick} {}

void Physics::setWorldBox(const Point& topLeft, const Point& bottomRight) {
    this->topLeft = topLeft;
    this->bottomRight = bottomRight;
}

void Physics::update(std::vector<Ball>& balls, std::vector<Dust>& dusts,
                     const size_t ticks) const {

    for (size_t i = 0; i < ticks; ++i) {
        // Один тик выполняется всегда в одном порядке: движение, стены, пары шаров.
        move(balls);
        collideWithBox(balls);
        collideBalls(balls, dusts);
    }
}

void Physics::collideBalls(std::vector<Ball>& balls,
                           std::vector<Dust>& dusts) const {
    for (auto a = balls.begin(); a != balls.end(); ++a) {
        for (auto b = std::next(a); b != balls.end(); ++b) {
            if (!a->isCollidable() || !b->isCollidable()) {
                // Некollidable-шары проходят друг сквозь друга.
                continue;
            }
            const double distanceBetweenCenters2 =
                distance2(a->getCenter(), b->getCenter());
            const double collisionDistance = a->getRadius() + b->getRadius();
            const double collisionDistance2 =
                collisionDistance * collisionDistance;

            // Если расстояние между центрами меньше суммы радиусов, круги пересеклись.
            if (distanceBetweenCenters2 < collisionDistance2) {
                processCollision(*a, *b, distanceBetweenCenters2, dusts);
            }
        }
    }
}

void Physics::collideWithBox(std::vector<Ball>& balls) const {
    for (Ball& ball : balls) {
        if (!ball.isCollidable()) {
            // Такие шары также не отражаются от границ мира.
            continue;
        }
        const Point p = ball.getCenter();
        const double r = ball.getRadius();
        // определяет, находится ли v в диапазоне (lo, hi) (не включая границы)
        auto isOutOfRange = [](double v, double lo, double hi) {
            return v < lo || v > hi;
        };

        // Проверяем центр с учётом радиуса: касается ли край шара стены.
        if (isOutOfRange(p.x, topLeft.x + r, bottomRight.x - r)) {
            Point vector = ball.getVelocity().vector();
            vector.x = -vector.x;
            ball.setVelocity(vector);
        } else if (isOutOfRange(p.y, topLeft.y + r, bottomRight.y - r)) {
            Point vector = ball.getVelocity().vector();
            vector.y = -vector.y;
            ball.setVelocity(vector);
        }
    }
}

void Physics::move(std::vector<Ball>& balls) const {
    for (Ball& ball : balls) {
        Point newPos =
            ball.getCenter() + ball.getVelocity().vector() * timePerTick;
        ball.setCenter(newPos);
    }
}

void Physics::processCollision(Ball& a, Ball& b,
                               double distanceBetweenCenters2,
                               std::vector<Dust>& dusts) const {
    // normal направлен от центра a к центру b и имеет длину 1.
    const Point normal =
        (b.getCenter() - a.getCenter()) / std::sqrt(distanceBetweenCenters2);

    // Velocity хранит скорость как Point, поэтому извлекаем её вектор.
    const Point aV = a.getVelocity().vector();
    const Point bV = b.getVelocity().vector();

    // Коэффициент p учитывает проекции скоростей на линию столкновения.
    const double p =
        2 * (dot(aV, normal) - dot(bV, normal)) / (a.getMass() + b.getMass());

    // Меняем скорости по формуле упругого столкновения.
    a.setVelocity(Velocity(aV - normal * p * a.getMass()));
    b.setVelocity(Velocity(bV + normal * p * b.getMass()));

    const Point contact = a.getCenter() + normal * a.getRadius();
    // Создаём визуальный эффект разлёта частиц из точки контакта.
    const Color color = a.getColor();
    constexpr double pi = 3.14159265358979323846;
    for (int i = 0; i < 10; ++i) {
        const double angle = 2.0 * pi * i / 10.0;
        const Point direction{std::cos(angle), std::sin(angle)};
        dusts.emplace_back(contact, Velocity{direction * 200.0}, color,
                             8.0, 0.8);
    }
}
