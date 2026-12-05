#import sys
#sys.stdin = open("input.txt", "r")

t = int(input())

def check(n, k, m):
    h = n // k
    r = n % k

    fullLayers = k * h * (h + 1) // 2
    remainderLayers = r * (h + 1)

    if ((fullLayers + remainderLayers) <= m):
        return True
    else:
        return False

for i in range(t):
    m, k = map(int, input().split())

    left = 0
    right = m

    ans = 0

    while left <= right:
        mid = right - (right - left) // 2

        if check(mid, k, m):
            ans = mid
            left = mid + 1
        else:
            right = mid - 1
    
    print(ans)