#include <iostream>
#include <iomanip>
#include <cmath>
#include <algorithm>

struct Vector3 {
    double x, y, z;
};

Vector3 scal_mul(const Vector3& a, const Vector3& b) {
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

double length(const Vector3& v) {
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

int main() {
    Vector3 a, b, c;
    std::cin >> a.x >> a.y >> a.z;
    std::cin >> b.x >> b.y >> b.z;
    std::cin >> c.x >> c.y >> c.z;

    double h = std::min({a.z, b.z, c.z});

    if (h <= 0) {
        std::cout << std::fixed << std::setprecision(10) << 0.0 << "\n";
        return 0;
    }

    // Масштабируем точки к плоскости z = h
    a = {a.x * h / a.z, a.y * h / a.z, h};
    b = {b.x * h / b.z, b.y * h / b.z, h};
    c = {c.x * h / c.z, c.y * h / c.z, h};

    Vector3 ab = {b.x - a.x, b.y - a.y, b.z - a.z};
    Vector3 ac = {c.x - a.x, c.y - a.y, c.z - a.z};

    double area = length(scal_mul(ab, ac)) / 2.0;

    double volume = area * h / 3.0;

    std::cout << std::fixed << std::setprecision(10) << volume << "\n";
}
