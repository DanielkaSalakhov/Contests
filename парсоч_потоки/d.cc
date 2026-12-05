#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
#include <cstring>

// нет смысла делить число на составные множители, так как они уменьшают количество операций, а не увеличивают
// поэтому работаем с простыми числами
// для каждого простого числа строим сеть и считаем максимальный поток, который соответствует количеству операций для этого простого числа
// итоговый ответ - сумма по всем простым числам

const int INF = 1e9;
const int MAXN = 105;
const int MAXE = 1000;

struct EDGE
{
    int to, c;
    EDGE * inv;
};

EDGE E[MAXE];
int e_sz = 0;
std::vector<EDGE*> G[MAXN];
bool F[MAXN];
int S, T;

void add_e(int from, int to, int cap)
{
    E[e_sz].to = to;
    E[e_sz].c = cap;
    E[e_sz].inv = &E[e_sz+1];
    
    E[e_sz+1].to = from;
    E[e_sz+1].c = 0;
    E[e_sz+1].inv = &E[e_sz];
    
    G[from].push_back(&E[e_sz]);
    G[to].push_back(&E[e_sz+1]);
    e_sz += 2;
}

int find_flow(int v, int mn = INF)
{
    if (v == T) return mn;
    F[v] = true;
    for (EDGE * e : G[v])
    {
        if (!F[e->to] && e->c > 0)
        {
            int flow = find_flow(e->to, std::min(mn, e->c)); 
            if (flow > 0)
            {
                e->c -= flow;
                e->inv->c += flow;
                return flow;
            }
        }
    }
    return 0;
}

// сколько раз число num делится на простой множитель p
int get_prime_power(int num, int p) {
    int count = 0;
    while (num % p == 0) {
        count++;
        num /= p;
    }
    return count;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int n, m;
    std::cin >> n >> m;

    std::vector<int> a(n + 1);
    std::set<int> all_primes;

    // читаем массив и ищем все все простые делители
    for (int i = 1; i <= n; ++i) {
        std::cin >> a[i];
        
        int temp = a[i];
        for (int d = 2; d * d <= temp; ++d) {
            if (temp % d == 0) {
                all_primes.insert(d);
                while (temp % d == 0) temp /= d;
            }
        }
        if (temp > 1) {
            all_primes.insert(temp);
        }
    }

    std::vector<std::pair<int, int>> pairs;
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        // удобно, чтобы в паре первый элемент всегда был нечетным (левая доля)
        if (u % 2 == 0) std::swap(u, v);
        pairs.push_back({u, v});
    }

    S = 0;
    T = n + 1;
    int total_operations = 0;

    // считаем поток отдельно для каждого простого числа
    for (int p : all_primes) {
        e_sz = 0;
        for (int i = 0; i <= T; ++i) {
            G[i].clear();
        }

        // ребра от источника к стоку
        for (int i = 1; i <= n; ++i) {
            int power = get_prime_power(a[i], p);
            if (power > 0) {
                if (i % 2 != 0) {
                    add_e(S, i, power); // от источника к нечетному
                } else {
                    add_e(i, T, power); // от четного к стоку
                }
            }
        }

        // строим ребра из нечетных в четные
        for (const auto &edge : pairs) {
            add_e(edge.first, edge.second, INF);
        }

        int max_flow = 0;
        while (true)
        {
            std::memset(F, 0, sizeof(F));
            int flow = find_flow(S);
            if (flow == 0) break;
            max_flow += flow;
        }

        total_operations += max_flow;
    }

    std::cout << total_operations << "\n";

    return 0;
}