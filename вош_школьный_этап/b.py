#import sys
#sys.stdin = open("input.txt", "r")

a = int(input())
b = int(input())
c = int(input())
d = int(input())

v1 = max(a + c, b + d)
v2 = max(a + d, c + b)

ans = min(v1, v2)

print(ans)