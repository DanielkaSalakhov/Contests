#import sys
import heapq
from collections import defaultdict

#sys.stdin = open('input.txt', 'r')

n = int(input())
graph = defaultdict(list)

matrix = []
for i in range(n):
    row = list(map(int, input().split()))
    matrix.append(row)
    for j, w in enumerate(row):
        if w != -1 and i != j:
            graph[i].append((j, w))

def dijkstra(start, cant_visit):
    distance = [float('inf')] * n
    visited = [False] * n
    distance[start] = 0
    heap = [(0, start)]
    while heap:
        current_distance, u = heapq.heappop(heap)
        if visited[u]:
            continue
        visited[u] = True
        if current_distance > distance[u]:
            continue
        for v, w in graph[u]:
            if u == start and v == cant_visit:
                continue
            next_distance = current_distance + w
            if not visited[v] and next_distance < distance[v]:
                distance[v] = next_distance
                heapq.heappush(heap, (next_distance, v))
    return distance

answers = []
# задача D не сработала таким макаром, но идея пригодится всегда
for v in range(n):
    min_distance = float("inf")
    for nei, wei in graph[v]:
        distation = dijkstra(nei, v)
        if distation[v] != float("inf"):
            min_distance = min(min_distance, distation[v] + wei)
    if min_distance == float("inf"):
        answers.append(-1)
    else:
        answers.append(min_distance)

for answer in answers:
    print(answer)