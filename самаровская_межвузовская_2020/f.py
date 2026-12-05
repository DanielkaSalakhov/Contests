import sys

#sys.stdin = open("input.txt", "r")
#sys.stdout = open("output.txt", "w")

# бегущая мигрень

n = int(input())

k = (n // 2) + 1

shots = []
for i in range(1, n + 1, 2):
    shots.append(i)

if n % 2 == 0:
    shots.append(n)
        
print(k)
print(*(shots))