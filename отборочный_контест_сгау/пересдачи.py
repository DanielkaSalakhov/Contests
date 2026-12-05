import sys
sys.stdin = open('input.txt', 'r')
sys.stdout = open('output.txt', 'w')

n = int(input())

exams = []

def check(M, exams):
    last_used_day = 0

    for t, c, i in exams:
        last_used_day = max(last_used_day + 1, t)
        # t + (M - c) - последний день, когда можно сдать
        # t - день начала сдачи
        # M - максимальный долг
        # c - базовая цена
        if last_used_day > t + (M - c):
            return False
    return True

for i in range(n):
    t, c = map(int, input().split())
    exams.append((t, c, i))

# максимальная c для левой границы
L = max(exam[1] for exam in exams)
R = L + 10**9
ans = R

while L + 1 < R:
    M = (L + R) // 2

    if check(M, exams):
        ans = M
        R = M - 1
    else:
        L = M + 1

schedule = [0] * len(exams)
current_day = 0

for t, c, id in exams:
    current_day = max(current_day + 1, t)
    schedule[id] = current_day

print(" ".join(map(str, schedule)))