"""Independent checker: expand sequence, rebuild walk from U/D/L/R moves, check self-avoidance, count H-H contacts."""
import sys,re
SEQ={"S100a":"PPPPPPHPHHPPPPPHHHPHHHHHPHHPPPPHHPPHHPHHHHHPHHHHHHHHHHPHHPHHHHHHHPPPPPPPPPPPHHHHHHHPPHPHHHPPPPPPHPHH",
"S100b":"PPPHHPPHHHHPPHHHPHHPHHPHHHHPPPPPPPPHHHHHHPPHHHHHHPPPPPPPPPHPHHPHHHHHHHHHHHPPHHHPHHPHPPHPHHHPPPPPPHHH",
"S85":"HHHHPPPPHHHHHHHHHHHHPPPPPPHHHHHHHHHHHHPPPHHHHHHHHHHHHPPPHHHHHHHHHHHHPPPHPPHHPPHHPPHPH"}
def contacts(name,moves):
    s=SEQ[name]; assert len(moves)==len(s)-1
    d={'U':(0,1),'D':(0,-1),'L':(-1,0),'R':(1,0)}
    p=[(0,0)]
    for m in moves: p.append((p[-1][0]+d[m][0],p[-1][1]+d[m][1]))
    assert len(set(p))==len(p),"not self-avoiding"
    pos={q:i for i,q in enumerate(p)}
    c=0
    for i,q in enumerate(p):
        if s[i]!='H':continue
        for dx,dy in d.values():
            j=pos.get((q[0]+dx,q[1]+dy))
            if j is not None and j>i+1 and s[j]=='H': c+=1
    return c
if __name__=="__main__":
    for line in sys.stdin:
        m=re.match(r"(\S+) seed \S+ E=(-?\d+).*moves=([UDLR]+)",line)
        if m:
            n,E,mv=m.groups(); c=contacts(n,mv); print(n,"claimed",E,"verified contacts",c,"OK" if c==-int(E) else "MISMATCH")
