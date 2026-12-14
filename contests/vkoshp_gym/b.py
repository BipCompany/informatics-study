f = open("handshakes.in")
fin = open("handshakes.out", "w")

input = f.readline

n = int(input())
a = list(map(int,input().split()))
ans = r =0
for i in reversed(a):
    ans = max(ans,i+r)
    r+=i>0
print(ans, file=fin)
