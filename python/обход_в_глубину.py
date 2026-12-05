#import sys
#sys.stdin = open('input.txt', 'r')
#sys.stdout = open('output.txt', 'w')

n, s = map(int, input().split())

s -= 1

graph = [list(map(int, input().split())) for i in range(n)]

visited = [False] * n

def dfs(v):
    visited[v] = True
    for u in range(n):
        if graph[v][u] == 1 and not visited[u]:
            dfs(u)

dfs(s)
print(sum(visited))