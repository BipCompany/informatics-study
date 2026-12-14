def main():
    n, m = map(int, input().split())

    times = []
    idx_name = [0] * n
    names = []
    inc = 0
    for _ in range(n):
        name, str_in, str_out = input().split()

        names.append(name)
        arr_in = list(map(int, str_in.split(':')))
        arr_out = list(map(int, str_out.split(':')))
        time_in = arr_in[0] * 60 + arr_in[1]
        time_out = arr_out[0] * 60 + arr_out[1]

        times.append((time_in, 2, inc))
        times.append((time_out, 1, inc))

        inc += 1

    times.sort()

    sz = 1
    while sz < m:
        sz <<= 1

    t = [100000000] * (sz * 2)
    for i in range(m):
        t[i + sz] = i + 1
    for i in range(sz - 1, 0, -1):
        t[i] = min(t[i * 2], t[i * 2 + 1])

    for time, op, name_id in times:

        if op == 2:
            if t[1] == 100000000:
                print("No solution")
                return
            idx_name[name_id] = t[1]
            idx = t[1] + sz - 1
            t[idx] = 100000000
            idx >>= 1
            while idx:
                t[idx] = min(t[idx * 2], t[idx * 2 + 1])
                idx >>= 1

        else:
            locker = idx_name[name_id]
            idx = locker + sz - 1
            t[idx] = locker
            idx >>= 1
            while idx:
                t[idx] = min(t[idx * 2], t[idx * 2 + 1])
                idx >>= 1

    for i in range(n):
        print(names[i], idx_name[i])

main()
