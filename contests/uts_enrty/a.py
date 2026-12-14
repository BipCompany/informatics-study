s = input()
n = len(s)

dpa = [0]
dpb = [0]
dpc = [0]
c = 0
for i in range(n):
    if s[i] == 'a':
        dpa.append(dpa[-1] + 1)
    else:
        dpa.append(dpa[-1])
    if s[i] == 'b':
        dpb.append(dpb[-1] + dpa[-1])
    if s[i] == 'c':
        c += dpb[-1]
print(c)
