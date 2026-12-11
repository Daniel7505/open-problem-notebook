import itertools,numpy as np
n=6;N=4**n
words=np.array(list(itertools.product(range(4),repeat=n)),dtype=np.int8)
def lev_all(n):
    A=words[:,None,:]; B=words[None,:,:]
    D=[[None]*(n+1) for _ in range(n+1)]
    z=np.zeros((N,N),dtype=np.int8)
    for i in range(n+1): D[i][0]=z+i
    for j in range(n+1): D[0][j]=z+j
    for i in range(1,n+1):
        for j in range(1,n+1):
            sub=D[i-1][j-1]+(words[:,None,i-1]!=words[None,:,j-1])
            D[i][j]=np.minimum(np.minimum(D[i-1][j]+1,D[i][j-1]+1),sub).astype(np.int8)
    return D[n][n]
np.save('DM6.npy',lev_all(n))
