import sys
sys.stdin = open('input.txt', 'r')
sys.stdout = open('output.txt', 'w')

def is_complementary(a, b):
    return (a == 'C' and b == 'G') or (a == 'G' and b == 'C') or \
           (a == 'A' and b == 'U') or (a == 'U' and b == 'A') or \
           (a == 'G' and b == 'U') or (a == 'U' and b == 'G')


s = input().strip()
n = len(s)

max_k = 0

for k in range(n // 2, 0, -1):
    for i in range(n - k):
        slice1 = s[i:i + k]
        for j in range(i + k + 5, n - k + 1):
            slice2 = s[j:j + k]

            ok = True

            for l in range(k):
                if not is_complementary(slice1[l], slice2[k - 1 - l]):
                    ok = False
                    break
            
            if ok:
                max_k = k
                break
        if max_k == k:
            break
    if max_k == k:
        break

print(max_k)