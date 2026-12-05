#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Point {
    int t;
    int x;
    int y;
};

void solve(const vector<Point>& points) {
    // algorithm Jarvis or convex hull algorithm can be implemented here

    
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int q;
    cin >> q;

    vector<Point> points(q);
    for (int i = 0; i < q; ++i) {
        cin >> points[i].t >> points[i].x >> points[i].y;
    }


}