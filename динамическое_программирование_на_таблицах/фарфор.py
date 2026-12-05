import sys
sys.stdin = open('input.txt', 'r')

n, m = map(int, input().split())

# dp[i] = max(sum)
dp = [0] + [-float("inf")] * (m)

for i in range(n):
    array = list(map(int, input().split()))
    num = array[0]
    # line = полка
    line = array[1:]
    maximum = [0] * (num + 1)

    for total in range(1, num + 1):
        # находим наибольший ущерб для всех m
        best = 0

        for left in range(total + 1):
            # перебор всех левых и правых частей полки
            right = total - left

            left_sum = sum(line[:left])
            right_sum = sum(line[num - right:])

            cost = left_sum + right_sum

            if cost > best:
                best = cost
        
        maximum[total] = best
    
    new_dp = dp

    for previous in range(m + 1):
        # обновляем dp, совмещая 2 полки
        if dp[previous] == -float("inf"):
            continue
        
        for current in range(1, num + 1):
            if previous + current <= m:
                result = dp[previous] + maximum[current]

                if result > new_dp[previous + current]:
                    new_dp[previous + current] = result

    dp = new_dp

# на m шаге будет больший ущерб
print(dp[m])