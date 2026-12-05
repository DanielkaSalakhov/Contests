import sys
sys.stdin = open('input.txt', 'r')
sys.stdout = open('output.txt', 'w')

n = int(input())

points = []

for i in range(n):
    x, y = map(int, input().split())
    points.append((x, y))

best = 0.0

for i in range(n):
    x1, y1 = points[i]

    for j in range(i + 1, n):
        x2, y2 = points[j]
        # max_left и max_right - максимальные площади по левую и правую сторону от отрезка
        max_left = 0.0
        max_right = 0.0

        for k in range(n):
            if k == i or k == j:
                continue

            x3, y3 = points[k]

            scal_mul = (x2 - x1) * (y3 - y1) - (y2 - y1) * (x3 - x1)
            area = abs(scal_mul) * 0.5

            if scal_mul > 0:
                if area > max_left:
                    max_left = area
            elif scal_mul < 0:
                if area > max_right:
                    max_right = area

        if max_left > 0 and max_right > 0:
            total = max_left + max_right
            if total > best:
                best = total

print("{:.9f}".format(best))