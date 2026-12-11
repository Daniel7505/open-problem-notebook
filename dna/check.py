"""Independent checker: reads words, verifies uniqueness, length, alphabet and pairwise Levenshtein distance >= d (exact DP)."""
import sys,itertools
def lev(a,b):
    p=list(range(len(b)+1))
    for i,x in enumerate(a,1):
        c=[i]
        for j,y in enumerate(b,1):
            c.append(min(p[j]+1,c[j-1]+1,p[j-1]+(x!=y)))
        p=c
    return p[-1]
def check(words,n,d):
    assert len(set(words))==len(words),"duplicates"
    assert all(len(w)==n and set(w)<=set("ACGT") for w in words),"bad word"
    m=min(lev(a,b) for a,b in itertools.combinations(words,2))
    return m>=d,m
if __name__=="__main__":
    d=int(sys.argv[1])
    for line in sys.stdin:
        if line.startswith("FOUND"):
            h,w=line.split("words:"); ws=w.split(); n=len(ws[0])
            ok,m=check(ws,n,d); print(h.strip()[:60],"size",len(ws),"min dist",m,"OK" if ok else "FAIL")
