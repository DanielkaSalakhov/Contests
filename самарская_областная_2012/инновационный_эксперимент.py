import sys
sys.stdin = open('input.txt', 'r')
sys.stdout = open('output.txt', 'w')

k = int(input())

if k == 1:
    print(1)
    print(1)
else:
    temp = k
    factors = []
    d = 2
    while d <= 10**5 and d * d <= temp:
        if temp % d == 0:
            power = 1
            while temp % d == 0:
                power *= d
                temp //= d
            factors.append(power)
        d += 1
    if temp > 1:
        factors.append(temp)
    
    total = sum(factors)
    
    if total > 10**5:
        print("No solution")
    elif temp > 1:
        print("No solution")
    else:
        result = []
        start = 1
        for length in factors:
            
            for i in range(length):
                result.append(start + (i + 1) % length)
            start += length
        
        print(total)
        print(' '.join(map(str, result)))