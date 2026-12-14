def main():
    n = int(input())
    s = input()
    st = []
    c = 0
    for i in range(n):
        if st and s[i] == ')':
            st.pop()
        elif s[i] == '(':
            st.append('(')
        else:
            c += 1
    print(c)



t = int(input())
for _ in range(t):
    main()
