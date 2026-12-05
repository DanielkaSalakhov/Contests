import sys
#sys.stdin = open('input.txt', 'r')
#sys.stdout = open('output.txt', 'w')

n = int(input())
points = []
for i in range(n):
    x, y = map(int, input().split())
    points.append((x, y))

# формула площади гаусса
total_area = 0
for i in range(n):
    x1, y1 = points[i]
    x2, y2 = points[(i + 1) % n]
    total_area += x1 * y2 - x2 * y1
total_area = abs(total_area)

min_difference = float('inf')
best_start = 0
best_end = 0

for i in range(n):
    for j in range(i + 2, i + n - 1):
        j_mod = j % n # для получения нормальных индексов
        
        area = 0
        k = i
        while k != j_mod:
            x1, y1 = points[k]
            # (k + 1) % n - переход в начало массива с конца
            x2, y2 = points[(k + 1) % n]
            area += x1 * y2 - x2 * y1
            k = (k + 1) % n
        
        x1, y1 = points[j_mod]
        x2, y2 = points[i]
        area += x1 * y2 - x2 * y1 # промежуточная сумма (удвоенная площадь)
        
        area1 = abs(area) / 2 # площадь от i до j
        area2 = total_area - area1 # площадь остальной части
        difference = abs(area1 - area2)

        if difference < min_difference:
            min_difference = difference
            best_start, best_end = i, j_mod

print(best_start + 1, best_end + 1)