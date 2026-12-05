import sys
sys.setrecursionlimit(2000)
sys.stdin = open('input.txt', 'r')
sys.stdout = open('output.txt', 'w')

# перебираем все варианты переводов для банков
def generate_variants(l, r):
    banks_part = banks[l:r]
    length = r - l
    res = []
    choice = [0] * length

    def dfs(i, total):
        if i == length:
            res.append((total, choice.copy()))
            return

        # не взяли
        choice[i] = 0
        dfs(i + 1, total)

        # взяли
        for j, val in enumerate(banks_part[i], start=1): # индекс с 1
            choice[i] = j
            dfs(i + 1, total + val)

    dfs(0, 0) # стартуем с нулевого банка и нулевой суммы
    return res

n, z = map(int, input().split())

banks = []
for i in range(n):
    data = list(map(int, input().split()))
    banks.append(data[1:])

mid = n // 2

left_array = generate_variants(0, mid)
right_array = generate_variants(mid, n)

# sum: choices
left_map = {}
for sumL, choiceL in left_array:
    if sumL not in left_map:
        left_map[sumL] = choiceL

ans = [0] * n

for sumR, choiceR in right_array:
    need = z - sumR
    if need in left_map:
        choiceL = left_map[need]

        # собираем ответ
        for i in range(len(choiceL)):
            ans[i] = choiceL[i]
        
        for i in range(len(choiceR)):
            ans[mid + i] = choiceR[i]
        
        break

print(*ans)