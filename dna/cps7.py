import sys
from ortools.sat.python import cp_model
f=sys.argv[1];TL=float(sys.argv[2]);L=open(f).read().split('\n');m_=int(L[0]);w=list(map(int,L[1].split()))
m=cp_model.CpModel();x=[m.NewBoolVar(str(i)) for i in range(m_)]
for i in range(m_):
    for j in map(int,L[2+i].split()):
        if j>i: m.AddBoolOr([x[i].Not(),x[j].Not()])
m.Maximize(sum(w[i]*x[i] for i in range(m_)))
s=cp_model.CpSolver();s.parameters.max_time_in_seconds=TL;s.parameters.num_workers=8
st=s.Solve(m);print(f,s.StatusName(st),s.ObjectiveValue(),"bound",s.BestObjectiveBound(),flush=True)
