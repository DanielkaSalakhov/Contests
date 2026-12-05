s = input()

# сколько скобочек нужно чтобы сделать строку правильной
count = 0
possible = True

for i in s:
    if i == "(":
        count += 1
    else:
        count -= 1
    
    if count < 0:
        possible = False
        break

if possible:
    print(s + ")" * count)
else:
    print("IMPOSSIBLE")