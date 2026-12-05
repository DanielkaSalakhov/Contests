import sys
sys.stdin = open('input.txt', 'r')
sys.stdout = open('output.txt', 'w')

n = input()

if len(n) > 26:
    print("IMPOSSIBLE")
else:
    used = [False] * 26
    result = list(n)
    
    for i in range(len(result)):
        idx = ord(result[i]) - ord('a')
        
        if used[idx]:
            for j in range(26):
                if not used[j] and chr(j + ord('a')) != result[i]:
                    result[i] = chr(j + ord('a'))
                    used[j] = True
                    break
            else:
                print("IMPOSSIBLE")
                sys.exit()
        else:
            used[idx] = True
    
    print(''.join(result))