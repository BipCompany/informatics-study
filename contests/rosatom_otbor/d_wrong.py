ROOT = 300

def convert_par(x):
    return int(x) - 1

def main():
    n = int(input())
    a = list(map(int, input().split()))
    big_k_added = [0] * n

    g = [[] for _ in range(n)]
    if n > 1:
        par = [0] + list(map(convert_par, input().split()))
        for i in range(1, n):
            g[par[i]].append(i)
    else:
        par = [0]

    depth = [0] * n
    tin = [0] * n
    tout = [0] * n
    order = [0] * (n + 1)
    t = -1
    st = [(0, False)]
    while st:
        v, is_exiting = st.pop()

        if is_exiting:
            tout[v] = t
            continue

        st.append((v, True))
        t += 1
        tin[v] = t
        order[tin[v]] = v

        for u in g[v]:
            depth[u] = depth[v] + 1
            st.append((u, False))

    lg = 1
    while (1 << lg) < n:
        lg += 1

    bin_asc = [[0] * n for _ in range(lg)]
    for v in range(n):
        bin_asc[0][v] = par[v]
    for k in range(1, lg):
        for v in range(n):
            bin_asc[k][v] = bin_asc[k - 1][bin_asc[k - 1][v]]

    by_tout_list = [[] for _ in range(n + 1)]
    for v in range(n):
        by_tout_list[tout[v]].append(v)

    # rems = [[[]] * k for k in range(1, ROOT + 1)]
    united = [[0] * (n + 1) for _ in range(ROOT)]
    idx = [[0] * n for _ in range(ROOT)]
    # start = [[0] * k for k in range(1, ROOT + 1)]
    R = [[0] * n for _ in range(ROOT)]
    # ptr = [[0] * k for k in range(1, ROOT + 1)]

    for k in range(1, ROOT + 1):
        rems_k = [[] for _ in range(k)]
        for i in range(n):
            rems_k[depth[order[i]] % k].append(order[i])

        idx_k = idx[k - 1]
        start_k = [0] * k
        cur = 0
        for r in range(k):
            start_k[r] = cur
            for v in rems_k[r]:
                idx_k[v] = cur
                cur += 1

        # for i in range(1, n + 1):
        #     tree_par = i + (i & -i)
        #     if tree_par <= n:
        #         united[tree_par] += united[i]

        R_k = R[k - 1]
        ptr_k = [0] * k
        for t in range(n):
            for u in by_tout_list[t]:
                r = depth[u] % k
                while ptr_k[r] < len(rems_k[r]) and tin[rems_k[r][ptr_k[r]]] <= t:
                    ptr_k[r] += 1
                R_k[u] = start_k[r] + ptr_k[r] - 1

    q = int(input())
    for _ in range(q):
        op, *args = map(int, input().split())

        if op == 1:
            v, k, x = args
            v -= 1

            # for big k
            if k > ROOT:
                big_k_added[v] += x

                while depth[v] >= k:
                    for i in range(lg):
                        if k & (1 << i):
                            v = bin_asc[i][v]
                    big_k_added[v] += x

            # for small
            else:
                pos = idx[k - 1][v] + 1
                while pos <= n:
                    united[k - 1][pos] += x
                    pos += pos & -pos

        else:
            v = args[0]
            v -= 1

            ans = 0

            #fenwick tree sum
            for k in range(ROOT):
                right = R[k][v] + 1
                left = idx[k][v]
                while right:
                    ans += united[k][right]
                    right -= right & - right
                while left:
                    ans -= united[k][left]
                    left -= left & -left

            print(ans + a[v] + big_k_added[v])


main()
