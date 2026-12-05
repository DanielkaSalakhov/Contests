import sys
sys.stdin = open('input.txt', 'r')
sys.stdout = open('output.txt', 'w')

t = int(input())

for i in range(t):
    n = int(input())
    a = list(map(int, input().split()))

    count = 0

    for i in range(n):
        for j in range(i + 1, n):
            for k in range(j + 1, n):
                if a[i] < a[j] < a[k]:
                    count += 1
    
    print(count)