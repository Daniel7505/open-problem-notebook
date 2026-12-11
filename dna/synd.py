# Borrowed from deletion/insertion-correcting codes (Varshamov-Tenengolts / Levenshtein / Helberg): restrict candidates to a syndrome class
# s(x)=sum_i i*x_i mod M (and optionally sum x_i mod 4), then exact max independent set inside the class.
import numpy as np,itertools,sys
from ortools.sat.python import cp_model
DM=np.load('DM6.npy');N=4096
W=np.array(list(itertools.product(range(4),repeat=6)))
pos=np.arange(1,7)
best=0;res=[]
def solve(pool,tl=10,workers=2):
    pool=list(pool)
    if len(pool)<31: return len(pool)>0 and 0,None
    m=cp_model.CpModel();x={v:m.NewBoolVar(str(v)) for v in pool}
    P=np.array(pool);sub=DM[np.ix_(P,P)]<4
    for i in range(len(P)):
        for j in range(i+1,len(P)):
            if sub[i,j]: m.AddBoolOr([x[pool[i]].Not(),x[pool[j]].Not()])
    m.Maximize(sum(x.values()))
    s=cp_model.CpSolver();s.parameters.max_time_in_seconds=tl;s.parameters.num_workers=workers
    st=s.Solve(m)
    if st in(cp_model.OPTIMAL,cp_model.FEASIBLE): return int(s.ObjectiveValue()),(s.StatusName(st),s.BestObjectiveBound())
    return 0,None
for M in (5,6,7,8,9,10,12):
    for a in range(M):
        pool=np.nonzero((W@pos)%M==a)[0]
        v,info=solve(pool)
        res.append((M,a,len(pool),v,info))
        print("sum i*x_i mod",M,"==",a,"pool",len(pool),"best",v,info,flush=True)
