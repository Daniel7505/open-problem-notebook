import pickle,sys,itertools,numpy as np,time
from ortools.sat.python import cp_model
g=sys.argv[1]; TL=float(sys.argv[2]); workers=int(sys.argv[3]); target=int(sys.argv[4]) if len(sys.argv)>4 else 0
cl=pickle.load(open('cliques6.pkl','rb'))
pw=4**np.arange(5,-1,-1)
if g=='trivial':
    orbs=[[v] for v in range(4096)]
else:
    orbs=[[int(np.dot(w,pw)) for w in o] for o in pickle.load(open(f'graphs/{g.split('_')[0]}_orbs.pkl','rb'))]
of=-np.ones(4096,dtype=int)
for i,o in enumerate(orbs):
    for v in o: of[v]=i
m=cp_model.CpModel(); x=[m.NewBoolVar(f"x{i}") for i in range(len(orbs))]
seen=set()
for q in cl:
    s=tuple(sorted(set(int(of[v]) for v in q if of[v]>=0)))
    if len(s)>1 and s not in seen: seen.add(s); m.AddAtMostOne([x[i] for i in s])
obj=sum(len(o)*x[i] for i,o in enumerate(orbs))
if target: m.Add(obj>=target)
else: m.Maximize(obj)
# hint from record code if given
if len(sys.argv)>5:
    code=[l.strip() for l in open(sys.argv[5]) if l.strip()]
    cv=set(int(''.join(w),4) for w in code)
    for i,o in enumerate(orbs): m.AddHint(x[i], all(v in cv for v in o))
print(g,"orbits",len(orbs),"constraints",len(seen),flush=True)
s=cp_model.CpSolver(); s.parameters.max_time_in_seconds=TL; s.parameters.num_workers=workers
t=time.time(); st=s.Solve(m)
print(g,"status",s.StatusName(st),"obj",s.ObjectiveValue() if not target else None,"bound",s.BestObjectiveBound() if not target else None,"t",round(time.time()-t),flush=True)
if st in (cp_model.OPTIMAL,cp_model.FEASIBLE):
    sol=[v for i,o in enumerate(orbs) if s.Value(x[i]) for v in o]
    ws=[''.join('ACGT'[int(c)] for c in np.base_repr(v,4).zfill(6)) for v in sol]
    print("size",len(ws)); open(f'cpsat_{g}_{len(ws)}.txt','w').write('\n'.join(ws)+'\n')
