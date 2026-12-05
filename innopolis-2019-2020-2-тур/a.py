s = input()
res = []

ops = {'+', '-', '*', '/'}

for char in s:
    if char in ops:
        res.append(f" {char} ")
    else:
        res.append(char)

result = "".join(res)
result = " ".join(result.split())

print(result)