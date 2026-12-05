n = input()
lenght = len(n)
last_digit = int(n[-1])

even_count = 0
for i in range(lenght - 1):
    if int(n[i]) % 2 == 0:
        even_count += 1

if last_digit % 2 == 0:
    result = (lenght - 1) + even_count
else:
    result = lenght - 1

print(result)