a = input()
n = len(a)

for m in range(1, n + 1):
    prefix = a[:m]
    if prefix != prefix[::-1]:
        continue
    
    if a[:n - m] == a[m:]:
        print(prefix)
        break