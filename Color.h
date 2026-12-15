#pragma once
#include <istream>

class Color {
  public:
    Color();
    Color(double red, double green, double blue);
    double red() const;
    double green() const;
    double blue() const;

  private:
    double r{};
    double g{};
    double b{};
};

// Читает три компоненты RGB в порядке red, green, blue.
// Закрытые поля цвета недоступны здесь напрямую, поэтому используем конструктор.
inline std::istream& operator>>(std::istream& stream, Color& color) {
    double red;
    double green;
    double blue;
    stream >> red >> green >> blue;
    color = Color(red, green, blue);
    return stream;
}
