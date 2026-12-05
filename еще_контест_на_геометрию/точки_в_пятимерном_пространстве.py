import sys
sys.stdin = open('input.txt', 'r')
sys.stdout = open('output.txt', 'w')

n = int(input())

cords = [tuple(map(int, input().split())) for i in range(n)]

good_cords = []

for i in range(n):
    bad = False
    for j in range(n):
        if i == j:
            continue
        for k in range(j + 1, n):
            if k == i:
                continue
            scal_mult = 0

            for d in range(5):
                scal_mult += (cords[j][d] - cords[i][d]) * (cords[k][d] - cords[i][d])
                #                         ↑                             ↑
                #                         |                             |
                #            ┌─────────────────────────┐   ┌─────────────────────────┐
                #            │   координаты от i до j  │   │   координаты от i до k  │
                #            └─────────────────────────┘   └─────────────────────────┘
            if scal_mult > 0:
                # |a| * |b| * cos(a) = скалярное произведение => если оно = 0 => cos(a) = 0 => a = 90 
                bad = True
                break
        if bad:
            break
    if not bad:
        good_cords.append(i + 1)

print(len(good_cords))
for i in good_cords:
    print(i)