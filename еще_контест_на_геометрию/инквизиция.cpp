#include <iostream>
#include <cmath>
#include <vector>
#include <iomanip>

const double EPS = 1e-9;

struct Point {
    double x;
    double y;
};

Point operator +(Point a, Point b) {
    return {a.x + b.x, a.y + b.y};
}

Point operator -(Point a, Point b) {
    return {a.x - b.x, a.y - b.y};
}

Point operator *(Point a, double b) {
    return {a.x * b, a.y * b};
}

double dot(Point a, Point b) {
    return a.x * b.x + a.y * b.y;
}

double cross(Point a, Point b) {
    return a.x * b.y - a.y * b.x;
}

double length(Point a) {
    return std::sqrt(dot(a, a));
}

bool inTriangle(Point p, Point a, Point b, Point c) {
    Point ab = b - a;
    Point ac = c - a;
    Point ap = p - a;
    Point bc = c - b;
    Point bp = p - b;
    Point ca = a - c;
    Point cp = p - c;

    double cross1 = cross(ab, ap);
    double cross2 = cross(bc, bp);
    double cross3 = cross(ca, cp);

    return (cross1 >= 0 && cross2 >= 0 && cross3 >= 0) || (cross1 <= 0 && cross2 <= 0 && cross3 <= 0);
}

bool intersect(Point a1, Point a2, Point b1, Point b2) {
    Point a = a2 - a1;
    Point b = b2 - b1;
    Point c = b1 - a1;

    double d = cross(a, b);
    if (fabs(d) < EPS) return false;

    double t = cross(c, b) / d;
    double u = cross(c, a) / d;

    return t > -EPS && t < 1 + EPS && u > -EPS && u < 1 + EPS;
}

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int n;
    std::cin >> n;
    std::vector<std::vector<Point>> triangles(n, std::vector<Point>(3));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < 3; j++) {
            std::cin >> triangles[i][j].x >> triangles[i][j].y;
        }
    }

    double ans = 0;
    // делим ребра на много маленьких отрезков
    const int MOD = 1000;

    // перебор всех треугольников
    for (int i = 0; i < n; i++) {
        // перебор ребер треугольника
        for (int e = 0; e < 3; e++) {
            Point A = triangles[i][e];
            // (e + 1) % 3 чтобы зациклиться на первый пункт после третьего
            Point B = triangles[i][(e + 1) % 3];

            // вектор маленького отрезка
            Point dir = (B - A) * (1.0 / MOD);
            double L = length(B - A);

            for (int s = 0; s < MOD; s++) {
                // для каждого маленького отрезка проверяем через середину входит она в другой треугольник или нет
                Point mid = A + dir * (s + 0.5);
                bool covered = false;
                for (int j = 0; j < n; j++) if (j != i) {
                    if (inTriangle(mid, triangles[j][0], triangles[j][1], triangles[j][2])) {
                        covered = true;
                        break;
                    }
                }
                if (!covered) {
                    ans += L / MOD;
                }
            }
        }
    }

    std::cout << std::fixed << std::setprecision(10) << ans << "\n";
}