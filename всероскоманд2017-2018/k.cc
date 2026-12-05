#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    vector<long long> x(4);
    cin >> x[0] >> x[1] >> x[2] >> x[3];

    sort(x.begin(), x.end());

    vector<long long> best_perm = x;
    
    long long best_N = x[0] * x[3] + x[2] * x[1]; // числитель
    long long best_D = x[1] * x[3]; // знаменатель

    vector<long long> current = x;

    while (next_permutation(current.begin(), current.end())) {
        long long cur_N = current[0] * current[3] + current[2] * current[1];
        long long cur_D = current[1] * current[3];

        if (cur_N * best_D < best_N * cur_D) {
            best_N = cur_N;
            best_D = cur_D;
            best_perm = current;
        }
    }

    cout << best_perm[0] << " " << best_perm[1] << " " << best_perm[2] << " " << best_perm[3] << "\n";

    return 0;
}