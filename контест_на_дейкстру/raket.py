import sys
import heapq
from collections import defaultdict

sys.stdin = open('input.txt', 'r')

cities = []

n, m, s = map(int, input().split())
graph = defaultdict(list)
for i in range(m):
    a, b, w = map(int, input().split())
    graph[a].append((b, w))
    graph[b].append((a, w))
    cities.append((a, b, w))

l = int(input())

distation = [float('inf')] * (n + 1)
distation[s] = 0
heap = [(0, s)]

while heap:
    current_distance, u = heapq.heappop(heap)

    if current_distance > distation[u]:
        continue
    
    for v, w in graph[u]:
        next_distance = current_distance + w
        if next_distance < distation[v]:
            distation[v] = next_distance
            heapq.heappush(heap, (next_distance, v))

answer = 0

for v in range(1, n + 1):
    if distation[v] == l:
        answer += 1

for u, v, w in cities:
    has_in_u = (distation[u] < l and l < distation[u] + w)
    has_in_v = (distation[v] < l and l < distation[v] + w)
    if has_in_u and has_in_v:
        # l = половина пути до ракет
        sum = distation[u] + distation[v] + w
        if sum == 2 * l:
            answer += 1
        elif sum > 2 * l:
            answer += 2
        # sum < 2l не может при has_in_u и has_in_v
    elif has_in_u or has_in_v:
        answer += 1

print(answer)