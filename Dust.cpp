#include "Dust.hpp"

Dust::Dust(const Point& center, const Velocity& velocity,
           const Color& color, double radius, double lifetime)
    : center{center}, velocity{velocity}, color{color}, radius{radius},
      lifetime{lifetime} {}

void Dust::setCenter(const Point& center) {
    this->center = center;
}

Point Dust::getCenter() const {
    return center;
}

Velocity Dust::getVelocity() const {
    return velocity;
}

void Dust::draw(Painter& painter) const {
    painter.draw(center, radius, color);
}

void Dust::update(double time) {
    // Частица движется по прямой и постепенно теряет время жизни.
    center = center + velocity.vector() * time;
    lifetime -= time;
}

bool Dust::isAlive() const {
    // Частица удаляется из мира после окончания времени жизни.
    return lifetime > 0.0;
}
