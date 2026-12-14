s = input()
n = len(s)

def solve(l, r):
    if r - l <= 1:
        return (0, False)

    mid = l + (r - l) // 2
    l1, f1 = solve(l, mid)
    l2, f2 = solve(mid, r)
    curmx = max(l1, l2)

    if s[l] == s[r - 1] and f1 == False and f2 == False:
        return (0, False)

    news = s[l:r]
    if news != news[::-1]:
        curmx = max(curmx, r - l)
    else:
        curmx = max(curmx, r - l - 1)

    return (curmx, True)


print(solve(0, n)[0])
