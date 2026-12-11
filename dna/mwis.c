// weighted independent set ILS. usage: mwis graphfile seed seconds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
static unsigned long long rs;static inline unsigned long long rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r");rs=atoll(argv[2])*0x9E3779B97F4A7C15ULL+7;double secs=atof(argv[3]);
  int m;fscanf(f,"%d",&m);int*w=malloc(m*4);for(int i=0;i<m;i++)fscanf(f,"%d",&w[i]);
  int**nb=malloc(m*sizeof(int*));int*dg=calloc(m,4);char line[1<<20];fgets(line,sizeof line,f);
  for(int i=0;i<m;i++){fgets(line,sizeof line,f);int cap=16;nb[i]=malloc(cap*4);char*p=line;int v,off;while(sscanf(p,"%d%n",&v,&off)==1){if(dg[i]==cap){cap*=2;nb[i]=realloc(nb[i],cap*4);}nb[i][dg[i]++]=v;p+=off;}}
  int*in=calloc(m,4),*bl=calloc(m,4); // bl[v]=number of in-set neighbours
  int cur=0,best=0;int*bestset=calloc(m,4);long long it=0;time_t t0=time(0);
  int*order=malloc(m*4);for(int i=0;i<m;i++)order[i]=i;
  #define ADD(v) {in[v]=1;cur+=w[v];for(int j=0;j<dg[v];j++)bl[nb[v][j]]++;}
  #define REM(v) {in[v]=0;cur-=w[v];for(int j=0;j<dg[v];j++)bl[nb[v][j]]--;}
  int*hist=calloc(64,4);
  while(1){
    // perturb: force-insert k random vertices
    int k=1+(rnd()%3);int*bk=malloc(m*4);memcpy(bk,in,m*4);int curbk=cur;
    for(int t=0;t<k;t++){int v=rnd()%m;if(in[v])continue;for(int j=0;j<dg[v];j++){int u=nb[v][j];if(in[u])REM(u)}ADD(v)}
    // greedy refill random order over free vertices (plus 1-swap improvement: vertex with exactly one blocker of smaller weight)
    for(int i=m-1;i>0;i--){int j=rnd()%(i+1);int t=order[i];order[i]=order[j];order[j]=t;}
    for(int r=0;r<3;r++){int ch=0;
      for(int ii=0;ii<m;ii++){int v=order[ii];if(in[v])continue;
        if(bl[v]==0){ADD(v);ch=1;}
        else if(bl[v]==1){int u=-1;for(int j=0;j<dg[v];j++)if(in[nb[v][j]]){u=nb[v][j];break;}
          if(w[v]>w[u]){REM(u);ADD(v);ch=1;}}}
      if(!ch)break;}
    if(cur>best){best=cur;memcpy(bestset,in,m*4);}
    if(cur<curbk-(rnd()%100<2?1:0)-0){ // reject
      // restore
      memset(bl,0,m*4);cur=0;memcpy(in,bk,m*4);for(int v=0;v<m;v++)if(in[v]){cur+=w[v];for(int j=0;j<dg[v];j++)bl[nb[v][j]]++;}
    }
    free(bk);
    it++;
    if((it&1023)==0&&time(0)-t0>secs)break;
  }
  printf("%s best=%d it=%lld\nSET",argv[1],best,it);for(int v=0;v<m;v++)if(bestset[v])printf(" %d",v);printf("\n");
}
