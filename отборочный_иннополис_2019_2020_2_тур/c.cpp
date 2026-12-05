#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

ll totalSum = 0;

void dfs(int u, vector<vector<int>> &adj, vector<ll> &a, vector<ll> &maxSubtree, vector<ll> &currentA) {
    vector<ll> maxChilds;

    for (int v : adj[u]) {
        dfs(v, adj, a, maxSubtree, currentA);

        if (maxSubtree[v] > 0) {
            maxChilds.push_back(maxSubtree[v]);
        }
    }

    // в вершине 0 монет значит можно добавить туда 2 монеты, нужно выбрать самые большие 2 монеты
    if (a[u] == 0) {
        if (maxChilds.size() >= 2) {
            sort(maxChilds.rbegin(), maxChilds.rend());
            currentA[u] = maxChilds[0] + maxChilds[1];

            maxSubtree[u] = currentA[u];
        } else if (maxChilds.size() == 1) {
            maxSubtree[u] = maxChilds[0];
            currentA[u] = 0;
        } else {
            maxSubtree[u] = 0;
            currentA[u] = 0;
        }
    } else {
        ll currentMax = a[u];
        for (ll m : maxChilds) {
            currentMax = max(currentMax, m);
        }

        maxSubtree[u] = currentMax;
        currentA[u] = a[u];
    }

    totalSum += currentA[u];
}

void solve() {
    int n;
    cin >> n;

    vector<vector<int>> adj(n + 1);

    for (int i = 2; i <= n; i++) {
        int p;
        cin >> p;

        adj[p].push_back(i);
    }

    vector<ll> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    // maxSubtree хранит максимальное значение монеты на текущем поддереве
    vector<ll> maxSubtree(n + 1, 0);
    // currentA хранит итоговое кол-во монет на каждой вершине после применения или неприменения операции
    vector<ll> currentA(n + 1, 0);

    totalSum = 0;

    dfs(1, adj, a, maxSubtree, currentA);

    cout << totalSum << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);

    solve();
}