#import sys
#sys.stdin = open("input.txt", "r")
#sys.stdout = open("output.txt", "w")

n = int(input().strip())

heights = list(map(int, input().split()))
directions = input().strip()

ans = [0] * n

# слева
stack = []

for i in range(n):
    if directions[i] == 'L':

        ans[i] += len(stack)

    # поддерживаем в стеке только полезных солдат
    # они больше никому правее не закроют обзор, так как текущий солдат выше их
    while stack and heights[stack[-1]] < heights[i]:
        stack.pop()
    stack.append(i)

# справа
stack = []

for i in range(n - 1, -1, -1):
    if directions[i] == 'R':

        ans[i] += len(stack)

    while stack and heights[stack[-1]] < heights[i]:
        stack.pop()
    stack.append(i)

print(*(ans))