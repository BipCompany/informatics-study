import heapq

n, T = map(int, input().split())

arr = []
for i in range(n):
    a, b = map(int, input().split())
    arr.append((b, a))

arr.sort()

sz = 1
while sz < n:
    sz *= 2
tree_cnt = [0] * (2 * sz)
tree_mx = [-float("inf")] * (2 * sz)

def update(pos, b, sel):
    ind = pos + sz - 1
