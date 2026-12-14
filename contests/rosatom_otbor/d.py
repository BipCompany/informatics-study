import sys
from bisect import bisect_left, bisect_right

def main():
    data = sys.stdin.buffer.read().split()
    p = 0

    n = int(data[p]); p += 1
    a = [int(x) for x in data[p:p + n]]; p += n

    par = [0] * n
    g_head = [-1] * n
    g_next = [-1] * n
    for i in range(1, n):
        par[i] = int(data[p]) - 1; p += 1
        g_next[i] = g_head[par[i]]
        g_head[par[i]] = i

    depth = [0] * n
    tin = [0] * n
    tout = [0] * n
    order = [0] * n
    t = 0
    stack = [(0, 0)]
    while stack:
        v, s = stack.pop()
        if s:
            tout[v] = t - 1
        else:
            tin[v] = t
            order[t] = v
            t += 1
            stack.append((v, 1))
            u = g_head[v]
            while u != -1:
                depth[u] = depth[v] + 1
                stack.append((u, 0))
                u = g_next[u]

    by_tout = [[] for _ in range(n)]
    for v in range(n):
        by_tout[tout[v]].append(v)

    q = int(data[p]); p += 1
    op_t = [0] * q
    op_v = [0] * q
    op_k = [0] * q
    op_x = [0] * q
    for i in range(q):
        tp = int(data[p]); p += 1
        op_t[i] = tp
        if tp == 1:
            op_v[i] = int(data[p]) - 1; p += 1
            op_k[i] = int(data[p]); p += 1
            op_x[i] = int(data[p]); p += 1
        else:
            op_v[i] = int(data[p]) - 1; p += 1

    answers = []
    type2_pos = []
    type2_idx = []
    for i in range(q):
        if op_t[i] == 2:
            type2_pos.append(i)
            type2_idx.append(len(answers))
            answers.append(a[op_v[i]])
    Q2 = len(answers)

    if Q2 == 0:
        return

    lg = max(1, n.bit_length())
    up = [par[:]]
    for _ in range(1, lg):
        prev = up[-1]
        up.append([prev[prev[v]] for v in range(n)])

    ROOT = 200

    small_ups = {}
    large_ups = []
    for i in range(q):
        if op_t[i] == 1:
            k = op_k[i]
            if k <= ROOT:
                if k not in small_ups:
                    small_ups[k] = []
                small_ups[k].append(i)
            else:
                large_ups.append(i)

    use_fenwick = {}
    for k, ups in small_ups.items():
        lo = bisect_left(type2_pos, ups[0])
        hi = bisect_right(type2_pos, ups[-1])
        fenwick_cost = 3 * n + (len(ups) + (hi - lo)) * 16
        direct_cost = 0
        for i in ups:
            direct_cost += depth[op_v[i]] // k + 1
        use_fenwick[k] = fenwick_cost < direct_cost * 8

    for k, ups in small_ups.items():
        if not use_fenwick[k]:
            continue

        rems = [[] for _ in range(k)]
        for v in order:
            rems[depth[v] % k].append(v)

        idx_k = [0] * n
        start = [0] * k
        cur = 0
        for r in range(k):
            start[r] = cur
            for v in rems[r]:
                idx_k[v] = cur
                cur += 1

        R_k = [0] * n
        ptr_k = [0] * k
        for tm in range(n):
            for u in by_tout[tm]:
                r = depth[u] % k
                lst = rems[r]
                pp = ptr_k[r]
                ln = len(lst)
                while pp < ln and tin[lst[pp]] <= tm:
                    pp += 1
                ptr_k[r] = pp
                R_k[u] = start[r] + pp - 1

        bit = [0] * (n + 1)

        lo = bisect_left(type2_pos, ups[0])
        hi = bisect_right(type2_pos, ups[-1])

        ui = 0; lu = len(ups); ti = lo
        while ui < lu and ti < hi:
            if ups[ui] < type2_pos[ti]:
                v = op_v[ups[ui]]; x = op_x[ups[ui]]
                pp = idx_k[v] + 1
                while pp <= n:
                    bit[pp] += x
                    pp += pp & -pp
                ui += 1
            else:
                v = op_v[type2_pos[ti]]
                s = 0
                pp = R_k[v] + 1
                while pp:
                    s += bit[pp]
                    pp -= pp & -pp
                pp = idx_k[v]
                while pp:
                    s -= bit[pp]
                    pp -= pp & -pp
                answers[type2_idx[ti]] += s
                ti += 1
        while ui < lu:
            v = op_v[ups[ui]]; x = op_x[ups[ui]]
            pp = idx_k[v] + 1
            while pp <= n:
                bit[pp] += x
                pp += pp & -pp
            ui += 1

        if hi < Q2:
            seen = set()
            needed = []
            for tt in range(hi, Q2):
                vv = op_v[type2_pos[tt]]
                if vv not in seen:
                    seen.add(vv)
                    needed.append(vv)
            fc = {}
            for vv in needed:
                s = 0
                pp = R_k[vv] + 1
                while pp:
                    s += bit[pp]
                    pp -= pp & -pp
                pp = idx_k[vv]
                while pp:
                    s -= bit[pp]
                    pp -= pp & -pp
                fc[vv] = s
            for tt in range(hi, Q2):
                answers[type2_idx[tt]] += fc[op_v[type2_pos[tt]]]

    direct = []
    for k, ups in small_ups.items():
        if use_fenwick[k]:
            continue
        direct.extend(ups)
    direct.extend(large_ups)
    direct.sort()

    if direct:
        direct_cnt = {}
        for i in direct:
            kk = op_k[i]
            direct_cnt[kk] = direct_cnt.get(kk, 0) + 1

        jump_cache = {}
        for kk, c in direct_cnt.items():
            if c * (n // kk) > 3 * n and len(jump_cache) < 10:
                jump = [0] * n
                stk = [(0, 0)]
                path = []
                while stk:
                    v, s = stk.pop()
                    if s:
                        path.pop()
                        continue
                    path.append(v)
                    d = depth[v]
                    if d >= kk:
                        jump[v] = path[d - kk]
                    stk.append((v, 1))
                    u = g_head[v]
                    while u != -1:
                        stk.append((u, 0))
                        u = g_next[u]
                jump_cache[kk] = jump

        big_added = [0] * n
        ui = 0; lu = len(direct); ti = 0
        while ui < lu and ti < Q2:
            if direct[ui] < type2_pos[ti]:
                i = direct[ui]
                v = op_v[i]; kk = op_k[i]; x = op_x[i]
                if kk in jump_cache:
                    jump = jump_cache[kk]
                    big_added[v] += x
                    while depth[v] >= kk:
                        v = jump[v]
                        big_added[v] += x
                else:
                    big_added[v] += x
                    while depth[v] >= kk:
                        kkk = kk; j = 0
                        while kkk:
                            if kkk & 1:
                                v = up[j][v]
                            kkk >>= 1
                            j += 1
                        big_added[v] += x
                ui += 1
            else:
                answers[type2_idx[ti]] += big_added[op_v[type2_pos[ti]]]
                ti += 1
        while ti < Q2:
            answers[type2_idx[ti]] += big_added[op_v[type2_pos[ti]]]
            ti += 1

    sys.stdout.write('\n'.join(map(str, answers)))

main()
# asdasdf
