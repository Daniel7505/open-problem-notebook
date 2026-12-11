import numpy as np,random
DM=np.load('DM6.npy'); N=4096
def greedy(order):
    ok=np.ones(N,bool);code=[]
    for v in order:
        if ok[v]: code.append(int(v)); ok&=DM[v]>=4
    return code
print("lexicode",len(greedy(range(N))))
random.seed(1);best=0;import collections;c=collections.Counter()
for t in range(3000):
    o=list(range(N));random.shuffle(o);c[len(greedy(o))]+=1
print("random greedy sizes",sorted(c.items()))
# min-degree-first greedy
deg=(DM<4).sum(1);print("mindeg greedy",len(greedy(np.argsort(deg,kind='stable'))))
