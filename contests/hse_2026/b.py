def main():
    n, q = map(int, input().split())
    a = list(map(int, input().split()))
    left = [0] * (n + 1)
    right = [0] * (n + 1)
    idx = [0] * (n + 1)

    st = []
    for i in range(n):
        idx[a[i]] = i
        c = 0
        while st and st[-1] < a[i]:
            st.pop()
            c += 1
        left[a[i]] = i - c
        st.append(a[i])
    st.clear()
    for i in range(n - 1, -1, -1):
        c = 0
        while st and st[-1] < a[i]:
            st.pop()
            c += 1
        right[a[i]] = i + c
        st.append(a[i])

    for _ in range(q):
        k, *b = map(int, input().split())

        prev = -1
        if (left[b[0]] > 0):
            print("NO")
            continue
        f = False
        for i in range(k - 1):
            if idx[b[i]] > idx[b[i + 1]]:
                f = True
                break
            l = max(prev + 1, left[b[i]])
            r = min(idx[b[i + 1]] - 1, right[b[i]])
            if (l > prev + 1 or r + 1 < idx[b[i + 1]]):
                f = True
                break
            prev = r

        if f:
            print("NO")
            continue
        if right[b[-1]] < (n - 1):
            print("NO")
            continue

        print("YES")


t = int(input())
for _ in range(t):
    main()
