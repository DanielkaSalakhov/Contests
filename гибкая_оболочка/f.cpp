#include <iostream>
#include <algorithm>
#include <vector>
#include <cmath>
#include <iomanip>

using namespace std;

struct Point3D
{
    double x, y, z;

    void read()
    {
        cin >> x >> y >> z;
    }
};

struct Point2D
{
    double x, y;

    bool operator<(const Point2D &o) const
    {
        if (abs(x - o.x) > 1e-9) return x < o.x;
        return y < o.y;
    }
};

// площадь сечения на высоте z
double get_area(double z, const vector<Point3D> &points)
{
    vector<Point2D> section_pts;
    int n = points.size();

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double z1 = points[i].z, z2 = points[j].z;
            if (min(z1, z2) <= z && z <= max(z1, z2)) {
                if (abs(z1 - z2) > 1e-9) {
                    double t = (z - z1) / (z2 - z1);
                    double x = points[i].x + t * (points[j].x - points[i].x);
                    double y = points[i].y + t * (points[j].y - points[i].y);
                    section_pts.push_back({x, y});
                } else if (abs(z1 - z) < 1e-9) {
                    section_pts.push_back({points[i].x, points[i].y});
                    section_pts.push_back({points[j].x, points[j].y});
                }
            }
        }
    }
    if (section_pts.empty()) return 0.0;

    sort(section_pts.begin(), section_pts.end());
    vector<Point2D> hull;

    for (int rep = 0; rep < 2; rep++) {
        int size = hull.size();
        for (const Point2D c : section_pts) {
            while ((int)hull.size() - size >= 2) {
                Point2D a = hull[hull.size() - 2];
                Point2D b = hull.back();
                if ((b.x - a.x) * (c.y - b.y) - (b.y - a.y) * (c.x - b.x) > 1e-9) {
                    break;
                }
                hull.pop_back();
            }
            hull.push_back(c);
        }
        reverse(section_pts.begin(), section_pts.end());
        hull.pop_back();
    }

    double area = 0;
    int m = hull.size();
    for (int i = 0; i < m; i++) {
        int j = (i + 1) % m;
        area += hull[i].x * hull[j].y - hull[j].x * hull[i].y;
    }
    return abs(area) / 2.0;
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    vector<Point3D> points(n);
    vector<double> z_levels;

    for (Point3D& p : points) {
        p.read();
        z_levels.push_back(p.z);
    }

    sort(z_levels.begin(), z_levels.end());
    z_levels.erase(unique(z_levels.begin(), z_levels.end()), z_levels.end());

    double z_min = z_levels.front();
    double z_max = z_levels.back();

    // полный объем по формуле усеченной пирамиды
    double total_volume = 0;
    for (size_t i = 0; i < z_levels.size() - 1; i++) {
        double z1 = z_levels[i];
        double z2 = z_levels[i + 1];
        
        double s1 = get_area(z1, points);
        double s2 = get_area(z2, points);

        total_volume += (z2 - z1) / 3.0 * (s1 + s2 + sqrt(s1 * s2));
    }

    double target_volume = total_volume * 0.90;

    double low = z_min;
    double high = z_max;
    
    for (int iter = 0; iter < 60; iter++) {
        double mid_water = low + (high - low) / 2.0;
        
        // список слоев под водой
        vector<double> current_layers;
        for (double z : z_levels) {
            if (z < mid_water) {
                current_layers.push_back(z);
            }
        }
        current_layers.push_back(mid_water);

        // объем погруженной части
        double current_volume = 0;
        for (size_t i = 0; i < current_layers.size() - 1; i++) {
            double z1 = current_layers[i];
            double z2 = current_layers[i + 1];

            double s1 = get_area(z1, points);
            double s2 = get_area(z2, points);

            current_volume += (z2 - z1) / 3.0 * (s1 + s2 + sqrt(s1 * s2));
        }

        if (current_volume < target_volume) {
            low = mid_water;
        } else {
            high = mid_water;
        }
    }

    cout << fixed << setprecision(15) << (low - z_min) << "\n";

    return 0;
}