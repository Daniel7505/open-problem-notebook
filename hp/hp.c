// REMC with pull moves for the 2D HP model. Usage: hp SEQ_NAME seed seconds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#define G 512
#define MAXN 128
typedef struct {int x[MAXN],y[MAXN]; short *grid; int E;} Rep;
static int n; static char seq[MAXN+1]; static int isH[MAXN];
static unsigned long long rs;
static inline unsigned long long rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
static inline double urand(){return (rnd()>>11)*(1.0/9007199254740992.0);}
static const int DX[4]={1,-1,0,0},DY[4]={0,0,1,-1};
#define GR(r,X,Y) (r)->grid[((Y)+G/2)*G+((X)+G/2)]
static int energy(Rep*r){int c=0;for(int i=0;i<n;i++)if(isH[i])for(int d=0;d<4;d++){int k=GR(r,r->x[i]+DX[d],r->y[i]+DY[d])-1;if(k>i+1&&isH[k])c++;}return -c;}
static int adj(int x1,int y1,int x2,int y2){return abs(x1-x2)+abs(y1-y2)==1;}
// propose+apply a random pull move; record changes for undo. returns 1 if applied
static int idxs[MAXN],ox[MAXN],oy[MAXN],nch;
static void setpos(Rep*r,int cnt,int*id,int*nx,int*ny){
  nch=cnt;for(int k=0;k<cnt;k++){idxs[k]=id[k];ox[k]=r->x[id[k]];oy[k]=r->y[id[k]];}
  for(int k=0;k<cnt;k++)GR(r,ox[k],oy[k])=0;
  for(int k=0;k<cnt;k++){r->x[id[k]]=nx[k];r->y[id[k]]=ny[k];GR(r,nx[k],ny[k])=id[k]+1;}
}
static void undo(Rep*r){
  for(int k=0;k<nch;k++)GR(r,r->x[idxs[k]],r->y[idxs[k]])=0;
  for(int k=0;k<nch;k++){r->x[idxs[k]]=ox[k];r->y[idxs[k]]=oy[k];GR(r,ox[k],oy[k])=idxs[k]+1;}
}
static int propose(Rep*r){
  int i=rnd()%n; int s=(rnd()&1)?1:-1;
  int id[MAXN],nx[MAXN],ny[MAXN],cnt=0;
  int isend=(i==0&&s==-1)||(i==n-1&&s==1); // chain end, nothing to anchor on that side -> end pull
  if(isend){
    // end pull: i is end, residues pulled along -s direction (toward interior) i.e. i-s neighbor... 
    int e=i, t=-s; // interior direction
    int d1=rnd()%4,d2=rnd()%4;
    int ax=r->x[e]+DX[d1],ay=r->y[e]+DY[d1];
    if(GR(r,ax,ay))return 0;
    int bx=ax+DX[d2],by=ay+DY[d2];
    if(GR(r,bx,by)||(bx==r->x[e]&&by==r->y[e]))return 0;
    id[cnt]=e;nx[cnt]=bx;ny[cnt]=by;cnt++;
    id[cnt]=e+t;nx[cnt]=ax;ny[cnt]=ay;cnt++;
    int px=ax,py=ay;
    for(int j=e+2*t;j>=0&&j<n;j+=t){
      if(adj(r->x[j],r->y[j],nx[cnt-1],ny[cnt-1]))break;
      id[cnt]=j;nx[cnt]=r->x[j-2*t];ny[cnt]=r->y[j-2*t];cnt++;
    }
    (void)px;(void)py;
    setpos(r,cnt,id,nx,ny);return 1;
  }
  int a=i+s; // anchor
  int AX=r->x[a],AY=r->y[a];
  int d=rnd()%4; int LX=AX+DX[d],LY=AY+DY[d];
  if(GR(r,LX,LY))return 0;
  if(abs(LX-r->x[i])!=1||abs(LY-r->y[i])!=1)return 0;
  int CX=r->x[i]+LX-AX,CY=r->y[i]+LY-AY;
  int p=i-s; // trailing
  id[cnt]=i;nx[cnt]=LX;ny[cnt]=LY;cnt++;
  if(p<0||p>=n){setpos(r,cnt,id,nx,ny);return 1;}
  if(CX==r->x[p]&&CY==r->y[p]){setpos(r,cnt,id,nx,ny);return 1;}
  if(GR(r,CX,CY))return 0;
  id[cnt]=p;nx[cnt]=CX;ny[cnt]=CY;cnt++;
  for(int j=i-2*s;j>=0&&j<n;j-=s){
    if(adj(r->x[j],r->y[j],nx[cnt-1],ny[cnt-1]))break;
    id[cnt]=j;nx[cnt]=r->x[j+2*s];ny[cnt]=r->y[j+2*s];cnt++;
  }
  setpos(r,cnt,id,nx,ny);return 1;
}
static int valid(Rep*r){
  for(int i=0;i+1<n;i++)if(!adj(r->x[i],r->y[i],r->x[i+1],r->y[i+1]))return 0;
  for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(r->x[i]==r->x[j]&&r->y[i]==r->y[j])return 0;
  return 1;
}
static void moves_str(Rep*r,char*out){for(int i=0;i+1<n;i++){int dx=r->x[i+1]-r->x[i],dy=r->y[i+1]-r->y[i];out[i]=dx==1?'R':dx==-1?'L':dy==1?'U':'D';}out[n-1]=0;}
int main(int argc,char**argv){
  const char*name=argv[1];rs=atoll(argv[2])*2654435761ULL+88172645463325252ULL;double secs=atof(argv[3]);
  const char*S;
  if(!strcmp(name,"S100a"))S="PPPPPPHPHHPPPPPHHHPHHHHHPHHPPPPHHPPHHPHHHHHPHHHHHHHHHHPHHPHHHHHHHPPPPPPPPPPPHHHHHHHPPHPHHHPPPPPPHPHH";
  else if(!strcmp(name,"S100b"))S="PPPHHPPHHHHPPHHHPHHPHHPHHHHPPPPPPPPHHHHHHPPHHHHHHPPPPPPPPPHPHHPHHHHHHHHHHHPPHHHPHHPHPPHPHHHPPPPPPHHH";
  else if(!strcmp(name,"S85"))S="HHHHPPPPHHHHHHHHHHHHPPPPPPHHHHHHHHHHHHPPPHHHHHHHHHHHHPPPHHHHHHHHHHHHPPPHPPHHPPHHPPHPH";
  else S=name;
  n=strlen(S);strcpy(seq,S);for(int i=0;i<n;i++)isH[i]=S[i]=='H';
  int R=8;double T[8];for(int k=0;k<R;k++)T[k]=0.30+k*(0.75-0.30)/(R-1);
  Rep rep[8];
  for(int k=0;k<R;k++){rep[k].grid=calloc(G*G,sizeof(short));for(int i=0;i<n;i++){rep[k].x[i]=i;rep[k].y[i]=0;GR(&rep[k],i,0)=i+1;}rep[k].E=energy(&rep[k]);}
  int best=0;char bm[MAXN];time_t t0=time(0);long long it=0;
  while(1){
    for(int k=0;k<R;k++){Rep*r=&rep[k];
      for(int st=0;st<2000;st++){
        int E0=r->E;
        if(!propose(r))continue;
        int E1=energy(r);
        if(E1<=E0||urand()<exp((E0-E1)/T[k])){r->E=E1;
          if(E1<best){best=E1;if(!valid(r)){fprintf(stderr,"INVALID\n");return 1;}moves_str(r,bm);printf("%s seed %s E=%d t=%lds moves=%s\n",name,argv[2],best,(long)(time(0)-t0),bm);fflush(stdout);}
        } else undo(r);
      }}
    it++;
    for(int k=(it&1);k+1<R;k+=2){double dd=(1.0/T[k]-1.0/T[k+1])*(rep[k].E-rep[k+1].E);
      if(dd>=0||urand()<exp(dd)){Rep tmp=rep[k];rep[k]=rep[k+1];rep[k+1]=tmp;}}
    if((it&63)==0&&time(0)-t0>secs)break;
  }
  printf("DONE %s seed %s best=%d\n",name,argv[2],best);
}
