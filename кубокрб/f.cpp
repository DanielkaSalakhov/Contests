#include <iostream>
#include <vector>
#include <algorithm>

typedef long long ll;

using namespace std;

const int MAXN = 50005;
const int LOGN = 16;

vector<int> adj[MAXN];
int up[MAXN][LOGN];
int depth[MAXN];

void dfs(int v, int p, int d) {
    depth[v] = d;
    up[v][0] = p;
    for (int i = 1; i < LOGN; i++) {
        up[v][i] = up[up[v][i - 1]][i - 1];
    }
    for (int to : adj[v]) {
        if (to != p) {
            dfs(to, v, d + 1);
        }
    }
}

int flca(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);
    for (int i = LOGN - 1; i >= 0; i--) {
        if (depth[u] - (1 << i) >= depth[v]) {
            u = up[u][i];
        }
    }
    if (u == v) return u;
    for (int i = LOGN - 1; i >= 0; i--) {
        if (up[u][i] != up[v][i]) {
            u = up[u][i];
            v = up[v][i];
        }
    }
    return up[u][0];
}

int getDist(int u, int v) {
    return depth[u] + depth[v] - 2 * depth[flca(u, v)];
}

int climb(int u, int k) {
    for (int i = 0; i < LOGN; i++) {
        if ((k >> i) & 1) {
            u = up[u][i];
        }
    }
    return u;
}

int getKthNodeOnPath(int u, int v, int lca, int k) {
    int dist_ul = depth[u] - depth[lca];
    if (k <= dist_ul) {
        return climb(u, k);
    } else {
        int dist_vf = depth[v] - depth[lca];
        int k_from_v = dist_ul + dist_vf - k;
        return climb(v, k_from_v);
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("input.txt", "r", stdin);

    int n;
    cin >> n;

    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1, 1, 0);

    int q;
    cin >> q;

    while (q--) {
        int d, f;
        int dt;
        cin >> d >> f >> dt;

        int lca = flca(d, f);
        int dist_df = getDist(d, f);
        
        
    }
}