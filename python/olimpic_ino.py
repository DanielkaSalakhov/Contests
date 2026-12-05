INF = 10**18

n = int(input())
dist = []

for i in range(n):
    row = list(map(int, input().split()))
    for j in range(n):
        if i != j and row[j] == 0:
            row[j] = INF
    dist.append(row)

for k in range(n):
    for i in range(n):
        for j in range(n):
            if dist[i][k] + dist[k][j] < dist[i][j]:
                dist[i][j] = dist[i][k] + dist[k][j]

for i in range(n):
    for j in range(n):
        if dist[i][j] == INF:
            print(0, end=" ")
        else:
            print(dist[i][j], end=" ")
    print()