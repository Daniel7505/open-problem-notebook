// Tabu search for k-subset of {0..3}^n with pairwise Levenshtein distance >= d.
// usage: ts n d k seed seconds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
static int n,d,N,K; static unsigned long long rs;
static inline unsigned long long rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static int lev(int a,int b){int A[8],B[8];for(int i=0;i<n;i++){A[i]=a&3;a>>=2;B[i]=b&3;b>>=2;}
  int D[9][9];for(int i=0;i<=n;i++){D[i][0]=i;D[0][i]=i;}
  for(int i=1;i<=n;i++)for(int j=1;j<=n;j++){int m=D[i-1][j-1]+(A[i-1]!=B[j-1]);int x=D[i-1][j]+1;if(x<m)m=x;x=D[i][j-1]+1;if(x<m)m=x;D[i][j]=m;}
  return D[n][n];}
int main(int argc,char**argv){
  n=atoi(argv[1]);d=atoi(argv[2]);K=atoi(argv[3]);rs=atoll(argv[4])*0x9E3779B97F4A7C15ULL+1234567;double secs=atof(argv[5]);
  N=1<<(2*n);
  int *deg=calloc(N,sizeof(int)); int **nb=malloc(N*sizeof(int*));
  // build adjacency lists
  unsigned char *bits=calloc((size_t)N*N/8,1);
  for(int a=0;a<N;a++){for(int b=a+1;b<N;b++)if(lev(a,b)<d){bits[((size_t)a*N+b)>>3]|=1<<(b&7);bits[((size_t)b*N+a)>>3]|=1<<(a&7);deg[a]++;deg[b]++;}}
  for(int a=0;a<N;a++){nb[a]=malloc(deg[a]*sizeof(int));int c=0;for(int b=0;b<N;b++)if(bits[((size_t)a*N+b)>>3]>>(b&7)&1)nb[a][c++]=b;}
  #define ADJ(a,b) ((bits[((size_t)(a)*N+(b))>>3]>>((b)&7))&1)
  fprintf(stderr,"graph built, deg(0)=%d\n",deg[0]);
  int *in=calloc(N,sizeof(int)),*cnt=calloc(N,sizeof(int)),*S=malloc(K*sizeof(int)),*pos=malloc(N*sizeof(int));
  long long *tabu=calloc(N,sizeof(long long));
  time_t t0=time(0);int bestf=1<<30;long long it=0;int restarts=0;
  while(1){
    // random init: greedy-ish random
    memset(in,0,N*sizeof(int));memset(cnt,0,N*sizeof(int));memset(tabu,0,N*sizeof(long long));
    int m=0;
    while(m<K){int v=rnd()%N;if(in[v])continue;in[v]=1;S[m]=v;pos[v]=m;m++;for(int j=0;j<deg[v];j++)cnt[nb[v][j]]++;}
    int f=0;for(int i=0;i<K;i++)f+=cnt[S[i]];f/=2;
    long long stall=0;int runbest=f;it=0;
    while(stall<2000000){
      it++;
      if(f==0){
        printf("FOUND n=%d d=%d k=%d seed=%s t=%lds words:",n,d,K,argv[4],(long)(time(0)-t0));
        for(int i=0;i<K;i++){int v=S[i];char w[9];for(int p=0;p<n;p++){w[p]="ACGT"[v&3];v>>=2;}w[n]=0;printf(" %s",w);}
        printf("\n");fflush(stdout);return 0;}
      // pick a random conflicted member
      int u=-1,c=0;for(int i=0;i<K;i++)if(cnt[S[i]]>0){c++;if(rnd()%c==0)u=S[i];}
      int bv=-1,bd=1<<30,ties=0;
      for(int v=0;v<N;v++){if(in[v])continue;int dl=cnt[v]-ADJ(u,v);
        if(tabu[v]>it && !(f+dl-cnt[u]<runbest))continue;
        if(dl<bd){bd=dl;bv=v;ties=1;}else if(dl==bd){ties++;if(rnd()%ties==0)bv=v;}}
      if(bv<0)continue;
      int delta=bd-cnt[u];
      // apply swap
      int p=pos[u];in[u]=0;for(int j=0;j<deg[u];j++)cnt[nb[u][j]]--;
      in[bv]=1;S[p]=bv;pos[bv]=p;for(int j=0;j<deg[bv];j++)cnt[nb[bv][j]]++;
      f+=delta;
      tabu[u]=it+7+rnd()%10;
      if(f<runbest){runbest=f;stall=0;}else stall++;
      if(f<bestf){bestf=f;fprintf(stderr,"[seed %s] best conflicts=%d (t=%lds)\n",argv[4],bestf,(long)(time(0)-t0));}
      if((it&0xfff)==0&&time(0)-t0>secs){printf("TIMEOUT n=%d d=%d k=%d seed=%s bestconf=%d restarts=%d\n",n,d,K,argv[4],bestf,restarts);return 0;}
    }
    restarts++;
  }
}
