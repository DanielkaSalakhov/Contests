import sys

sys.stdin = open('input.txt', 'r')
sys.stdout = open('output.txt', 'w')

k = int(input())
s = input()

length = len(s)
max_length = 0

# количество букв
arr = [0] * 26
count_of_chars = 0

best_left = 0
best_right = 0
# два указателя
left = 0
for right in range(length):
    indx_right = ord(s[right]) - ord('a')
    if arr[indx_right] == 0:
        count_of_chars += 1
    arr[indx_right] += 1
    
    while count_of_chars > k:
        indx_left = ord(s[left]) - ord('a')
        arr[indx_left] -= 1
        if arr[indx_left] == 0:
            count_of_chars -= 1
        left += 1
    
    cur_length = right - left + 1
    if cur_length > max_length:
        max_length = cur_length
        best_left = left
        best_right = right

print(best_left + 1, best_right + 1)