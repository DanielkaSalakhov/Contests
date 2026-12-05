#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    //freopen("input.txt", "r", stdin);
    //freopen("output.txt", "w", stdout);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n + 1);

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<bool> is_neighbor_of_1(n + 1, false);
    for (int neighbor : adj[1]) {
        is_neighbor_of_1[neighbor] = true;
    }

    long long total_paths = 0;

    for (int b = 2; b <= n; ++b) {
        long long neighbor_count = 0;

        for (int neighbor : adj[b]) {
            if (is_neighbor_of_1[neighbor]) {
                neighbor_count++;
            }
        }

        if (neighbor_count >= 2) {
            total_paths += neighbor_count * (neighbor_count - 1);
        }
    }

    cout << total_paths << "\n";

    return 0;
}