from collections import deque
import sys

sys.stdin = open('input.txt', 'r')
sys.stdout = open('output.txt', 'w')

n = int(input())
words = [input().strip() for _ in range(n)]

graph = [[] for _ in range(n)]
length = len(words[0])

# добавляем в граф слова, которые отличаются на одну букву
for i in range(n):
    for j in range(i + 1, n):
        difference = 0

        for k in range(length):
            if words[i][k] != words[j][k]:
                difference += 1
                if difference > 1:
                    break
        if difference == 1:
            graph[i].append(j)
            graph[j].append(i)

visited = [False] * n
parent = [-1] * n

queue = deque()

start = 0
end = n - 1

visited[start] = True
queue.append(start)

found = False

while queue:
    current = queue.popleft()

    if current == end:
        found = True
        break

    for neighbor in graph[current]:
        if not visited[neighbor]:
            visited[neighbor] = True
            parent[neighbor] = current
            queue.append(neighbor)

if found:
    path = []
    while end != -1:
        path.append(words[end])
        end = parent[end]
    path.reverse()
    print(len(path))
    for word in path:
        print(word)
else:
    print("FAIL")