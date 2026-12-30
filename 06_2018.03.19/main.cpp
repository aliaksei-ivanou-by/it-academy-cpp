#include <iostream>

class Figure {
public:
    virtual ~Figure() = default;
    virtual double area() const = 0;
};

class Square : public Figure {
public:
    explicit Square(double side) : side_(side) {}
    double area() const override { return side_ * side_; }

private:
    double side_;
};

class Rect : public Figure {
public:
    Rect(double width, double height) : width_(width), height_(height) {}
    double area() const override { return width_ * height_; }

private:
    double width_;
    double height_;
};

double x2(const Figure& figure)
{
    return 2 * figure.area();
}

int main()
{
    std::cout << "Square: " << x2(Square(3)) << '\n';
    std::cout << "Rectangle: " << x2(Rect(3, 4)) << '\n';
}
