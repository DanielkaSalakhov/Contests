#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int n;
    double v, u;

    cin >> n >> v >> u;

    vector<double> arr(n);

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    sort(arr.begin(), arr.end());

    double total_eaten = 0;
    double current_sum = 0;

    for (int k = 1; k <= n; k++) {
        current_sum += arr[k - 1];
        double eaten = current_sum + u / (u + k * v);

        if (eaten > total_eaten) {
            total_eaten = eaten;
        }
    }

    cout << fixed << setprecision(6) << total_eaten << "\n";

    return 0;
}