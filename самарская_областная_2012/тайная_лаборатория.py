import sys
import heapq

sys.stdin = open('input.txt', 'r')
sys.stdout = open('output.txt', 'w')

def dijkstra(n, graph, max_level):
    dist = [float("inf")] * (n + 1)
    dist[1] = 0
    pq = [(0, 1)]

    while pq:
        current_dist, u = heapq.heappop(pq)

        if current_dist > dist[u]:
            continue

        if u == n:
            return current_dist

        for v, d, s in graph[u]:
            if s <= max_level and dist[u] + d < dist[v]:
                dist[v] = dist[u] + d
                heapq.heappush(pq, (dist[v], v))

    return float("inf")

n, m = map(int, input().split())

graph = [[] for i in range(n + 1)]

for i in range(m):
    x, y, d, s = map(int, input().split())
    graph[x].append((y, d, s))
    graph[y].append((x, d, s))

T = int(input())

left = 1
right = 10**6

level = None
time = float("inf")

while left + 1 < right:
    mid = (left + right) // 2
    min_time = dijkstra(n, graph, mid)

    if min_time <= T:
        right = mid - 1
        level = mid
        time = min_time
    else:
        left = mid + 1

if level is None:
    print("NO")
else:
    print("YES")
    print(level, time)