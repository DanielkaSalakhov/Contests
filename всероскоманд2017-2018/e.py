import sys
#sys.stdin = open("input.txt", "r")
#sys.stdout = open("output.txt", "w")

sys.setrecursionlimit(5000)

def f(s: str) -> str:
    s_list = list(s)
    n = len(s_list)
    
    for i in range(1, n):
        if s_list[i] == s_list[i - 1]:

            if s_list[i] < '9':
                s_list[i] = chr(ord(s_list[i]) + 1)

                for j in range(i + 1, n):
                    s_list[j] = '1' if s_list[j - 1] == '0' else '0'
            else:
                prefix = int("".join(s_list[:i + 1])) + 1
                new_prefix = str(prefix)
                
                new_s = new_prefix.ljust(n, '0')
                return f(new_s)
                
    return "".join(s_list)

n = int(input())
n += 1

ans = f(str(n))

print(ans)