import sys
sys.stdin = open('input.txt', 'r')
sys.stdout = open('output.txt', 'w')

n = int(input())
points = []

for i in range(n):
    x, y = map(int, input().split())
    points.append((x, y))

def triangle_area(a, b, c):
    x1 = b[0] - a[0]
    y1 = b[1] - a[1]
    x2 = c[0] - a[0]
    y2 = c[1] - a[1]
    return abs(x1 * y2 - x2 * y1) / 2

def is_inside(a, b, c, p):
    def ray(p, a, b):
        px, py = p
        ax, ay = a
        bx, by = b

        if ay > by:
            ax, ay, bx, by = bx, by, ax, ay

        if ay == by:
            return False

        if not (ay < py <= by):
            return False
        
        # (bx - ax) / (by - ay) = наклон отрезка()
        # (py - ay) = высота отрезка до точки
        # точка = начало отрезка + высота * наклон(k)
        x_int = ax + (py - ay) * (bx - ax) / (by - ay)

        return x_int > px
    cnt = 0
    if ray(p, a, b):
        cnt += 1
    if ray(p, b, c):
        cnt += 1
    if ray(p, c, a):
        cnt += 1
    return cnt % 2 == 1

best = 0

for i in range(n):
    for j in range(i+1, n):
        for k in range(j+1, n):
            a, b, c = points[i], points[j], points[k]
            cnt = 0
            for t in range(n):
                if t == i or t == j or t == k:
                    continue
                if is_inside(a, b, c, points[t]):
                    cnt += 1
            best = max(best, cnt)

print(best)