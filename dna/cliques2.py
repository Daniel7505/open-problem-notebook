import itertools,numpy as np,pickle,time
A='0123'
def nb(s):
    out=set()
    L=len(s)
    for i in range(L): out.add(s[:i]+s[i+1:])
    for i in range(L+1):
        for a in A: out.add(s[:i]+a+s[i:])
    for i in range(L):
        for a in A:
            if a!=s[i]: out.add(s[:i]+a+s[i+1:])
    out.discard(s); return out
idx={''.join(p):i for i,p in enumerate(itertools.product(A,repeat=6))}
centers=[''.join(p) for L in (5,6,7) for p in itertools.product(A,repeat=L)]
t=time.time()
ball={}
for c in centers:
    b=[idx[w] for w in nb(c) if len(w)==6]
    if len(c)==6: b.append(idx[c])
    ball[c]=frozenset(b)
print("balls",time.time()-t,flush=True)
cl=set(ball.values())
cset=set(centers)
for c in centers:
    for d in nb(c):
        if d in cset and d>c: cl.add(ball[c]|ball[d])
print("raw cliques",len(cl),time.time()-t,flush=True)
DM=np.load('DM6.npy')
# coverage check: mark covered conflict pairs
cov=np.zeros((4096,4096),dtype=bool)
bad=0
for q in cl:
    q=np.fromiter(q,int); 
    if DM[np.ix_(q,q)].max()>3: bad+=1
    cov[np.ix_(q,q)]=True
conf=(DM<4)&(DM>0)
print("non-cliques",bad,"uncovered conflict pairs",int((conf&~cov).sum()//2),"total",int(conf.sum()//2),flush=True)
# remove cliques strictly contained in others? skip; save
pickle.dump([tuple(sorted(q)) for q in cl],open('cliques6.pkl','wb'))
