n = int(input())

s = n * (n + 1) // 2
if s & 1:
    print("NO")

else:
    print("YES")
    s1 = 0
    s1_arr = []
    s2_arr = []
    i = n
    for i in range(n, 0, -1):
        if s1 + i <= s // 2:
            s1_arr.append(i)
            s1 += i
        else:
            s2_arr.append(i)

    print(len(s1_arr))
    print(*s1_arr)
    print(len(s2_arr))
    print(*s2_arr)
