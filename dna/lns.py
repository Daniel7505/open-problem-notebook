# Large-neighbourhood search seeded from the 30-word record: keep 30-r words, solve the rest EXACTLY (CP-SAT), look for r+1 completion.
import numpy as np,random,sys,itertools,time
from ortools.sat.python import cp_model
DM=np.load('DM6.npy');N=4096
code=[int(l.strip().translate(str.maketrans('0123','0123')),4) for l in open(sys.argv[1]) if l.strip()]
r=int(sys.argv[2]);secs=float(sys.argv[3]);seed=int(sys.argv[4]);random.seed(seed)
t0=time.time();trials=0;maxfound=0
while time.time()-t0<secs:
    rem=random.sample(code,r);keep=[c for c in code if c not in rem]
    ok=np.all(DM[np.ix_(range(N),keep)]>=4,axis=1);ok[keep]=False
    cand=np.nonzero(ok)[0]
    m=cp_model.CpModel();x={int(v):m.NewBoolVar(str(v)) for v in cand}
    sub=DM[np.ix_(cand,cand)]<4
    for i in range(len(cand)):
        for j in np.nonzero(sub[i,i+1:])[0]+i+1: m.AddBoolOr([x[int(cand[i])].Not(),x[int(cand[j])].Not()])
    m.Maximize(sum(x.values()))
    s=cp_model.CpSolver();s.parameters.max_time_in_seconds=60;s.parameters.num_workers=1
    st=s.Solve(m);trials+=1
    val=int(s.ObjectiveValue());opt=s.StatusName(st)
    if len(keep)+val>maxfound: maxfound=len(keep)+val
    if len(keep)+val>=31:
        sol=keep+[v for v in x if s.Value(x[v])]
        print("FOUND31",[''.join('ACGT'[int(c)] for c in np.base_repr(v,4).zfill(6)) for v in sol],flush=True);break
    if trials%20==0: print(f"r={r} seed={seed} trials={trials} cand={len(cand)} last_total={len(keep)+val} {opt} max={maxfound}",flush=True)
print("DONE r",r,"seed",seed,"trials",trials,"max total",maxfound)
