import sys,itertools,numpy as np
from check import check
# conflict sets of non-code words within a code; find A (mutually compatible, |A|=k+1) with |union conflict sets|<=k
def lev(a,b):
    p=list(range(len(b)+1))
    for i,x in enumerate(a,1):
        c=[i]
        for j,y in enumerate(b,1): c.append(min(p[j]+1,c[j-1]+1,p[j-1]+(x!=y)))
        p=c
    return p[-1]
code=[l.strip() for l in open(sys.argv[1]) if l.strip() and not l.startswith('#')]
if set(''.join(code))<=set('0123'): code=[''.join('ACGT'[int(c)] for c in w) for w in code]
D=int(sys.argv[2]); KMAX=int(sys.argv[3])
allw=[''.join(p) for p in itertools.product('ACGT',repeat=6)]
cs={}
for w in allw:
    if w in code: continue
    s=frozenset(i for i,c in enumerate(code) if lev(w,c)<D)
    if len(s)<=KMAX: cs[w]=s
import collections
print("non-code words by #conflicting code words:",sorted(collections.Counter(len(s) for s in cs.values()).items()))
cand=sorted(cs,key=lambda w:len(cs[w])); print("candidates",len(cand))
best=[0,None]
sys.setrecursionlimit(10000)
nodes=0
def dfs(A,U,start):
    global nodes; nodes+=1
    gain=len(A)-len(U)
    if gain>best[0]: best[0]=gain;best[1]=(list(A),set(U)); print("gain",gain,"A",A,"removed",sorted(U),flush=True)
    for i in range(start,len(cand)):
        w=cand[i]; U2=U|cs[w]
        if len(U2)>KMAX: continue
        if any(lev(w,a)<D for a in A): continue
        A.append(w); dfs(A,U2,i+1); A.pop()
dfs([],frozenset(),0)
print("nodes",nodes,"best gain",best[0])
if best[0]>0:
    A,U=best[1]; new=[c for i,c in enumerate(code) if i not in U]+A; print(len(new),check(new,6,D)); open('swap_result.txt','w').write('\n'.join(new))
