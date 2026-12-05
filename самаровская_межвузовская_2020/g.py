import sys
import random

#sys.stdin = open("input.txt", "r")
#sys.stdout = open("output.txt", "w")

sys.setrecursionlimit(5000)

def query(nut_indx, bolt_indx):
    print(f"? {nut_indx} {bolt_indx}")
    sys.stdout.flush()
    return input().strip()

def solve(nuts, bolts, ans):
    if not nuts:
        return
    
    if len(nuts) == 1:
        ans[nuts[0]] = bolts[0]
        return

    # опорная гайка
    nut_pivot = random.choice(nuts)
    
    left_bolts = []
    right_bolts = []
    matched_bolt = None
    
    # делим болты относительно опорной гайки
    for b in bolts:
        res = query(nut_pivot, b)
        if res == '<':
            right_bolts.append(b)
        elif res == '>':
            left_bolts.append(b)
        else:
            matched_bolt = b
            
    # соответствие для опорных элементов
    ans[nut_pivot] = matched_bolt
    
    left_nuts = []
    right_nuts = []
    
    # делим гайки относительно найденного подходящего болта
    for n in nuts:
        if n == nut_pivot:
            continue
        res = query(n, matched_bolt)
        if res == '<':
            left_nuts.append(n)
        else:
            right_nuts.append(n)

    solve(left_nuts, left_bolts, ans)
    solve(right_nuts, right_bolts, ans)

n = int(input())

nuts = list(range(1, n + 1))
bolts = list(range(1, n + 1))

ans = {}

solve(nuts, bolts, ans)

result = [ans[i] for i in range(1, n + 1)]
print("!", *result)
sys.stdout.flush()