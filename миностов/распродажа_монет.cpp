#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

struct DSU
{
    int anc[100005];
    int rnk[100005];

    void init(int sz)
    {
        for (int i = 0; i <= sz; i++)
        {
            anc[i] = i;
            rnk[i] = 0;
        }
    }

    int get_leader(int v)
    {
        return anc[v] = (anc[v] == v ? v : get_leader(anc[v]));
    }

    bool unite(int v, int u)
    {
        u = get_leader(u);
        v = get_leader(v);
        if (u == v)
            return false;
        if (rnk[u] < rnk[v])
            std::swap(u, v);
        anc[v] = u;
        if (rnk[u] == rnk[v])
            rnk[u]++;
        return true;
    }
};

struct Edge
{
    int u, v, c, id;
};

std::vector<std::pair<int, int>> adj[100005];
bool visited[100005];
std::vector<int> tree_order;

void dfs(int u)
{
    visited[u] = true;
    for (auto &edge : adj[u])
    {
        int v = edge.first;
        int id = edge.second;
        if (!visited[v])
        {
            tree_order.push_back(id);
            dfs(v);
        }
    }
}

int main()
{
    freopen("input.txt", "r", stdin);

    int n, k;
    std::cin >> n >> k;

    std::vector<Edge> edges(k);
    for (int i = 0; i < k; ++i)
    {
        std::cin >> edges[i].u >> edges[i].v >> edges[i].c;
        edges[i].id = i + 1;
    }

    sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b)
    {
        return a.c > b.c;
    });

    DSU dsu;
    dsu.init(n);

    std::vector<int> cycle_edges;
    for (const auto &e : edges)
    {
        if (dsu.unite(e.u, e.v))
        {
            adj[e.u].push_back({e.v, e.id});
            adj[e.v].push_back({e.u, e.id});
        }
        else
        {
            cycle_edges.push_back(e.id);
        }
    }

    for (int i = 1; i <= n; ++i)
    {
        if (!visited[i])
            dfs(i);
    }

    for (int id : cycle_edges)
        std::cout << id << " ";

    for (int id : tree_order)
    {
        std::cout << id << " ";
    }
    std::cout << "\n";

    return 0;
}
