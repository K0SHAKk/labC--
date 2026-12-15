#pragma once
#include <cmath>
#include <istream>

// Пара чисел: используется и как координаты точки, и как двумерный вектор.
class Point {
  public:
    Point() = default;
    inline Point(double x, double y) : x{x}, y{y} {};
    double x{};
    double y{};
};

inline Point operator-(const Point& lhs, const Point& rhs) {
    return {lhs.x - rhs.x, lhs.y - rhs.y};
}

inline Point operator+(const Point& lhs, const Point& rhs) {
    return {lhs.x + rhs.x, lhs.y + rhs.y};
}

inline Point operator*(const Point& p, double scalar) {
    return {p.x * scalar, p.y * scalar};
}

inline Point operator/(const Point& p, double scalar) {
    return {p.x / scalar, p.y / scalar};
}

// Квадрат расстояния: позволяет сравнивать расстояния без вычисления корня.
inline double distance2(const Point& lhs, const Point& rhs) {
    const Point delta = lhs - rhs;
    return delta.x * delta.x + delta.y * delta.y;
}

// Чтение двух чисел из потока прямо в исходную точку (передана по ссылке).
// Возврат того же потока позволяет писать stream >> point1 >> point2.
inline std::istream& operator>>(std::istream& stream, Point& point) {
    return stream >> point.x >> point.y;
}
