from collections import defaultdict
import heapq

n, m, k = map(int, input().split())

graph = defaultdict(list)
edges = []

for i in range(m):
    a, b, w = map(int, input().split())
    edges.append((a, b, w))
    graph[a].append((b, w, i + 1))
    graph[b].append((a, w, i + 1))

for v in graph:
    graph[v].sort()

dist = [float('inf')] * (n + 1)
used_edge = [0] * (n + 1)
dist[1] = 0

heap = [(0, 1)]
while heap:
    d, v = heapq.heappop(heap)
    if d > dist[v]:
        continue
    for u, w, edge_id in graph[v]:
        if dist[u] > dist[v] + w:
            dist[u] = dist[v] + w
            used_edge[u] = edge_id
            heapq.heappush(heap, (dist[u], u))

result_edges = []
for i in range(2, n + 1):
    if used_edge[i] != 0:
        result_edges.append(used_edge[i])

if len(result_edges) > k:
    result_edges = result_edges[:k]

print(len(result_edges))
print(*result_edges)