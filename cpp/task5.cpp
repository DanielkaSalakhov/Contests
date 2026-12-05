#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define MAXM 500010

typedef uint32_t uint;
typedef uint64_t ull;

int k, n, m;
int** children;
int* child_count;
int** edge_u;
int** edge_v;
int* edge_count;
uint* a;
uint* ans;

int* parent;
int* sz;
uint* sum1;
uint* sum2;
uint* sum3;
uint* sum4;
ull total_F;

const ull MOD = 1ULL << 32;

uint mul_mod(uint x, uint y) {
    return (ull)x * y % MOD;
}

uint pow2(uint x) { return mul_mod(x, x); }
uint pow3(uint x) { return mul_mod(x, pow2(x)); }
uint pow4(uint x) { return mul_mod(x, pow3(x)); }

ull contribution(int r) {
    ull s1 = sum1[r], s2 = sum2[r], s3 = sum3[r], s4 = sum4[r];
    if (k == 1) {
        return s1;
    } else if (k == 2) {
        ull res = (s1 * s1 - s2);
        if (res % 2 != 0) res += MOD;
        return res / 2;
    } else if (k == 3) {
        ull res = (s1 * s1 * s1 - 3 * s1 * s2 + 2 * s3);
        while (res % 6 != 0) res += MOD;
        return res / 6;
    } else {
        ull res = (s1 * s1 * s1 * s1 - 6 * s1 * s1 * s2 + 8 * s1 * s3 + 3 * s2 * s2 - 6 * s4);
        while (res % 24 != 0) res += MOD;
        return res / 24;
    }
}

int find_set(int v) {
    while (parent[v] != v) v = parent[v];
    return v;
}

void union_sets(int u, int v) {
    u = find_set(u);
    v = find_set(v);
    if (u == v) return;
    if (sz[u] < sz[v]) {
        int temp = u;
        u = v;
        v = temp;
    }
    
    total_F -= contribution(u);
    total_F -= contribution(v);
    
    parent[v] = u;
    sz[u] += sz[v];
    sum1[u] += sum1[v];
    sum2[u] += sum2[v];
    sum3[u] += sum3[v];
    sum4[u] += sum4[v];
    
    total_F += contribution(u);
}

void dfs(int box) {
    for (int i = 0; i < child_count[box]; i++) {
        dfs(children[box][i]);
    }
    
    for (int i = 0; i < edge_count[box]; i++) {
        union_sets(edge_u[box][i], edge_v[box][i]);
    }
    
    ans[box] = total_F % MOD;
}

int main() {
    scanf("%d", &k);
    scanf("%d %d", &n, &m);
    
    children = (int**)malloc((n+1) * sizeof(int*));
    child_count = (int*)calloc(n+1, sizeof(int));
    int* temp_child_count = (int*)calloc(n+1, sizeof(int));
    
    for (int i = 2; i <= n; i++) {
        int p;
        scanf("%d", &p);
        child_count[p]++;
    }
    
    for (int i = 1; i <= n; i++) {
        children[i] = (int*)malloc(child_count[i] * sizeof(int));
    }
    
    rewind(stdin);
    scanf("%d %d", &k, &n, &m);
    for (int i = 2; i <= n; i++) {
        int p;
        scanf("%d", &p);
        children[p][temp_child_count[p]++] = i;
    }
    free(temp_child_count);
    
    edge_u = (int**)malloc((n+1) * sizeof(int*));
    edge_v = (int**)malloc((n+1) * sizeof(int*));
    edge_count = (int*)malloc((n+1) * sizeof(int));
    
    for (int i = 1; i <= n; i++) {
        scanf("%d", &edge_count[i]);
        edge_u[i] = (int*)malloc(edge_count[i] * sizeof(int));
        edge_v[i] = (int*)malloc(edge_count[i] * sizeof(int));
        for (int j = 0; j < edge_count[i]; j++) {
            scanf("%d %d", &edge_u[i][j], &edge_v[i][j]);
        }
    }
    
    a = (uint*)malloc((m+1) * sizeof(uint));
    for (int i = 1; i <= m; i++) {
        scanf("%u", &a[i]);
    }
    
    ans = (uint*)malloc((n+1) * sizeof(uint));
    
    parent = (int*)malloc((m+1) * sizeof(int));
    sz = (int*)malloc((m+1) * sizeof(int));
    sum1 = (uint*)malloc((m+1) * sizeof(uint));
    sum2 = (uint*)malloc((m+1) * sizeof(uint));
    sum3 = (uint*)malloc((m+1) * sizeof(uint));
    sum4 = (uint*)malloc((m+1) * sizeof(uint));
    
    for (int i = 1; i <= m; i++) {
        parent[i] = i;
        sz[i] = 1;
        sum1[i] = a[i];
        sum2[i] = pow2(a[i]);
        sum3[i] = pow3(a[i]);
        sum4[i] = pow4(a[i]);
    }
    
    total_F = 0;
    for (int i = 1; i <= m; i++) {
        total_F += contribution(i);
    }
    
    dfs(1);
    
    for (int i = 1; i <= n; i++) {
        printf("%u", ans[i]);
        if (i < n) printf(" ");
    }
    printf("\n");
    
    for (int i = 1; i <= n; i++) {
        free(children[i]);
        free(edge_u[i]);
        free(edge_v[i]);
    }
    free(children);
    free(child_count);
    free(edge_u);
    free(edge_v);
    free(edge_count);
    free(a);
    free(ans);
    free(parent);
    free(sz);
    free(sum1);
    free(sum2);
    free(sum3);
    free(sum4);
    
    return 0;
}