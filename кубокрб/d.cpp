#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>

typedef long long ll;

using namespace std;

// const ll AXIS = 2000000000;

struct Point {
    ll x, y;
};

bool doesExistsTwoEqualDists(const Point &p, const vector<Point> &points) {
    ll sz = points.size();

    vector<ll> distances(sz);

    for (ll i = 0; i < sz; i++) {
        ll dx = p.x - points[i].x;
        ll dy = p.y - points[i].y;

        distances[i] = dx * dx + dy * dy;
    }

    sort(distances.begin(), distances.end());

    for (ll i = 0; i < sz-1; i++) {
        if (distances[i] == distances[i+1]) {
            return false;
        }
    }

    return true;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("input.txt", "r", stdin);
    
    int n;
    cin >> n;
    
    // vector<Point> pointsOnSquare;
    vector<Point> points(n);
    
    for (int i = 0; i < n; i++) {
        ll x, y;
        cin >> x >> y;

        points[i].x = x;
        points[i].y = y;      
    }

    random_device rd;

    auto time = chrono::steady_clock::now().time_since_epoch().count();

    mt19937_64 rng(rd() ^ time);

    uniform_int_distribution<ll> cord(0, 1000000000);
    uniform_int_distribution<int> side(0, 3);

    while (true) {
        Point p;
        int s = side(rng);
        ll c = cord(rng);

        if (s == 0) {
            p = {0, c};
        } else if (s == 1) {
            p = {1000000000, c};
        } else if (s == 2) {
            p = {c, 0};
        } else {
            p = {c, 1000000000};
        }

        if (doesExistsTwoEqualDists(p, points)) {
            cout << p.x << " " << p.y << "\n";
            return 0;
        }
    }
}