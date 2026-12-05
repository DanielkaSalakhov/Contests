import sys
#sys.stdin = open('input.txt', 'r')
#sys.stdout = open('output.txt', 'w')

input = sys.stdin.readline

n, p = map(int, input().split())
a = list(map(int, input().split()))
q = int(input())

cur_pos = p - 1

for i in range(q):
    command = input()

    if command == "moveLeft" and cur_pos > 0:
        cur_pos -= 1
    elif command == "moveRight" and cur_pos < len(a) - 1:
        cur_pos += 1
    elif command == "print":
        print(a[cur_pos])
    elif command.startswith("insertLeft"):
        act, num = command.split()
        num = int(num)
        a.insert(cur_pos, num)
        cur_pos += 1
    elif command.startswith("insertRight"):
        act, num = command.split()
        num = int(num)
        a.insert(cur_pos + 1, num)