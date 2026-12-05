import sys

sys.stdin = open('input.txt', 'r')
sys.stdout = open('output.txt', 'w')

k, n = map(int, sys.stdin.readline().split())
c = list(map(int, sys.stdin.readline().split()))

# список пар C и индексов
topics = [(c[i], i) for i in range(n)]

# сортируем для того, чтобы брать наименьшие и заполнить остаток k оставшимся местом
topics.sort()

result = [0] * n
another = k

# Заполняем темы с наименьшими c_i
for c_i, indx in topics:
    if another >= c_i:
        result[indx] = c_i
        another -= c_i
    else:
        result[indx] = another
        break

print(''.join(map(str, result)))