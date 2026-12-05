#import sys
#sys.stdin = open("input.txt", "r")
#sys.stdout = open("output.txt", "w")

from collections import defaultdict

n, m = map(int, input().split())

graph = defaultdict(list)

for i in range(m):
    a, b = map(int, input().split())
    graph[a].append(b)
    graph[b].append(a)

for i in range(n):
    print(len(graph[i + 1]))