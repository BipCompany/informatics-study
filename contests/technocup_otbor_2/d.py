import sys


input = sys.stdin.readline

def main():
    n, q = map(int, input().split())
    s = input().strip()

    p0 = [0] * (n + 1)
    p1 = [0] * (n + 1)
    for i, ch in enumerate(s, 1):
        p0[i] = p0[i - 1] + (1 if ch == '0' else 0)
        p1[i] = p1[i - 1] + (1 if ch == '1' else 0)

    lz = [0] * (n + 1)
    cur = 0
    for i in range(1, n + 1):
        if s[i - 1] == '0':
            cur = i
        lz[i] = cur

    rz = [n + 1] * (n + 2)
    cur = n + 1
    for i in range(n, 0, -1):
        if s[i - 1] == '0':
            cur = i
        rz[i] = cur

    for _ in range(q):
        l, r = map(int, input().split())

        z = p0[r] - p0[l - 1]
        o = p1[r] - p1[l - 1]

        if o == 0:
            print(1 if z == 0 else 0)
            continue
        if z == 0:
            print((o + 1) & 1)
            continue

        ans = o & 1
        if s[l - 1] == '1':
            ans ^= 1
        if s[r - 1] == '1':
            ans ^= 1

        if o >= 2:
            f1 = l if s[l - 1] == '1' else (rz[l] + 1 if rz[l] <= r else r + 1)
            l1 = r if s[r - 1] == '1' else (lz[r] - 1 if lz[r] >= l else l - 1)
            if f1 < l1 and (p0[l1] - p0[f1 - 1]) > 0 and (p1[l1] - p1[f1 - 1]) >= 2 and \
            ((p0[l1] - p0[f1 - 1]) & 1) == 0:
                    ans ^= 1

        print(ans & 1)

#     bid = [0] * (n + 1)
#     blen = [0]
#
#     i = 1
#     m = 0
#     while i <= n:
#         if s[i - 1] == '1':
#             m += 1
#             j = i
#             while j <= n and s[j - 1] == '1':
#                 bid[j] = m
#                 j += 1
#             blen.append(j - i)
#             i = j
#         else:
#             i += 1
#
#     podd = [0] * (m + 1)
#     for b in range(1, m + 1):
#         podd[b] = podd[b - 1] + (blen[b] & 1)
#
#     next = [m + 1] * (n + 2)
#     prev = [0] * (n + 2)
#
#     cur = 0
#     for i in range(1, n + 1):
#         if bid[i]:
#             cur = bid[i]
#         prev[i] = cur
#
#     cur = m + 1
#     for i in range(n, 0, -1):
#         if bid[i]:
#             cur = bid[i]
#         next[i] = cur
#
#     for _ in range(q):
#         l, r = map(int, input().split())
#         z = p0[r] - p0[l - 1]
#         if z == 0:
#             print((r - l + 2) & 1)
#             continue
#
#         lb = next[l]
#         rb = prev[r]
#         if s[l - 1] == '1':
#             lb += 1
#         if s[r - 1] == '1':
#             rb -= 1
#
#         if lb > rb:
#             print(0)
#         else:
#             cnt = podd[rb] - podd[lb - 1]
#             print(1 if cnt > 0 else 0)

main()
