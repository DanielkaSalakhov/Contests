#import sys
#sys.stdin = open('input.txt', 'r')
#sys.stdout = open('output.txt', 'w')

n = int(input())
graph = [list(map(int, input().split())) for i in range(n)]
empty = input()

edges_color = list(map(int, input().split()))
count = 0

for i in range(n):
    for j in range(i + 1, n):
        if graph[i][j] == 1 and edges_color[i] != edges_color[j]:
            count += 1

print(count)