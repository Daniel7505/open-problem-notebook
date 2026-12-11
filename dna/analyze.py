import sys,itertools,collections
from check import lev
ws=[l.strip() for l in open(sys.argv[1]) if l.strip() and not l.startswith('#')]
print(len(ws),"words"); 
dist=collections.Counter(lev(a,b) for a,b in itertools.combinations(ws,2)); print("pair distance histogram",sorted(dist.items()))
print("letter usage",sorted(collections.Counter(''.join(ws)).items()))
for p in range(6): print("pos",p,sorted(collections.Counter(w[p] for w in ws).items()))
# nearest-neighbor distance per word
nn=collections.Counter(min(lev(a,b) for b in ws if b!=a) for a in ws); print("per-word min dist",sorted(nn.items()))
# symmetry: which of 24 perms x {id,rev} map code to itself
S=set(ws)
for perm in itertools.permutations('0123'):
    for rev in (0,1):
        m=lambda w:(''.join(perm[int(c)] for c in w))[::-1 if rev else 1]
        if all(m(w) in S for w in ws): print("sym:",perm,"rev" if rev else "")
# how many words of the full space could still be added at distance>=3 (near-misses) /  min distance to code
allw=[''.join(p) for p in itertools.product('0123',repeat=6)]
md=collections.Counter(min(lev(a,b) for b in ws) for a in allw if a not in S); print("dist-to-code of all non-code words",sorted(md.items()))
