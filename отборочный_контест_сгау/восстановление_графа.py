import sys

sys.stdin = open('input.txt', 'r')
#sys.stdout = open('output.txt', 'w')

n = int(input())

matrix = []

for i in range(n):
    stir = list(map(int,input().split()))
    matrix.append(stir)

for i in range(n):
    for j in range(n):
        for k in range(n):
            # чтобы в матрице были только кратчайшие пути должно выполняться правило треугольника
            if matrix[i][j] > matrix[i][k] + matrix[k][j]:
                print(-1)
                exit()

graph = [[0] * n for g in range(n)]

for i in range(n):
    for j in range(n):
        # петли
        if i == j:
            graph[i][j] = 0
            continue
        
        need_path = True
        
        for k in range(n):
            # уже есть кратчайший путь через k
            # k не должен быть i или j тк k лежит между ними
            if k != i and k != j and matrix[i][k] + matrix[k][j] == matrix[i][j]:
                need_path = False
                break
        
        if need_path:
            graph[i][j] = matrix[i][j]

for stir in graph:
    print(" ".join(map(str, stir)))