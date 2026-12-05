#import sys
#sys.stdin = open('input.txt', 'r')
#sys.stdout = open('output.txt', 'w')

s = input().strip()
q = int(input())

n = len(s)
for requests in range(q):
    l, r = map(int, input().split())
    l -= 1
    r -= 1
    
    orig = 0
    power = 1
    for i in range(l, r + 1):
        if s[i] == '1':
            orig = (orig + power) % 3
        power = (power * 2) % 3
    
    cnt = 0
    for k in range(l, r):
        if s[k] == s[k + 1]:
            continue
        
        wk = pow(2, k - l, 3)
        wk1 = (wk * 2) % 3
        
        old_c = 0
        if s[k] == '1':
            old_c = (old_c + wk) % 3
        if s[k + 1] == '1':
            old_c = (old_c + wk1) % 3
        
        new_c = 0
        if s[k + 1] == '1':
            new_c = (new_c + wk) % 3
        if s[k] == '1':
            new_c = (new_c + wk1) % 3
        
        new_val = (orig - old_c + new_c) % 3
        if new_val == 0:
            cnt += 1
    
    print(cnt)