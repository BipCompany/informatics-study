f = open("agro.in")
fin = open("agro.out", "w")

input = f.readline

n = int(input())
a = list(map(int, input().split()))

if n < 3:
    print(1, n, file=fin)

else:
    ends = []
    starts = []
    starts.append(0)
    for i in range(n - 2):
        if a[i] == a[i + 1] == a[i + 2]:
            ends.append(i + 2)
            starts.append(i + 1)

    ends.append(n)
    mx = 0
    args = (0, 0)
    for i in range(len(starts)):
        if mx < ends[i] - starts[i]:
            mx = ends[i] - starts[i]
            args = (starts[i] + 1, ends[i])

    print(*args, file=fin)
