count = 0

for x in range(100, 999):
    a = 0
    b = 0

    while x > 0:
        a = a + 1
        b = b + (x % 10)
        x = x // 10

    if a == 3 and b == 24:
        count += 1

print(count)