n, k = map(int, input().split())
line = list(input())

answer = 0

for i in range(1, n):
    if line[i] == line[i - 1]:
        for j in range(k):
            color = chr(ord('A') + j)
            if color != line[i - 1] and (i == n - 1 or color != line[i + 1]):
                line[i] = color
                answer += 1
                break

print(answer)
print("".join(line))