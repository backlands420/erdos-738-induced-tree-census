/* geng PRUNE + OUTPROC: triangle-free graphs with no induced copy of tree T (T chosen by env TREE738).
   PRUNE rejects an intermediate graph if the last vertex lies in an induced copy of T.
   OUTPROC writes every generated graph that is not 3-colourable. */
#include "gtools.h"
#include <stdlib.h>
static int TK; static unsigned TA[10]; static int tinit=0;
static unsigned G[32]; static int GN;
static int ord[10], par[10]; static int mp[10];
static void settree(void){
  const char*e=getenv("TREE738"); int t=e?atoi(e):0; int E[10][2]; int m=0;
  if(t==0){ TK=7; int x[][2]={{0,1},{0,2},{0,3},{3,4},{0,5},{5,6}}; m=6; memcpy(E,x,sizeof x);} /* S(1,1,2,2) */
  else if(t==1){ TK=6; int x[][2]={{0,1},{0,2},{0,3},{1,4},{1,5}}; m=5; memcpy(E,x,sizeof x);} /* S(2,2) double star */
  else if(t==2){ TK=6; int x[][2]={{0,1},{0,2},{0,3},{0,4},{4,5}}; m=5; memcpy(E,x,sizeof x);} /* S(1,1,1,2) */
  else { TK=6; int x[][2]={{0,1},{0,2},{2,3},{0,4},{4,5}}; m=5; memcpy(E,x,sizeof x);} /* S(1,2,2) */
  for(int i=0;i<TK;i++) TA[i]=0; for(int i=0;i<m;i++){TA[E[i][0]]|=1u<<E[i][1]; TA[E[i][1]]|=1u<<E[i][0];}
  tinit=1; fprintf(stderr,"tree %d with %d vertices\n",t,TK);
}
static int ext(int i,unsigned used){
  if(i==TK) return 1;
  int t=ord[i]; unsigned cand=G[mp[par[t]]]&~used;
  /* t must be non-adjacent to all mapped s except its parent */
  for(int j=0;j<i;j++){ int s=ord[j]; if(s!=par[t]) cand&=~G[mp[s]]; }
  while(cand){ int u=__builtin_ctz(cand); cand&=cand-1; mp[t]=u; if(ext(i+1,used|1u<<u)) return 1; }
  return 0;
}
static int hasT_through(int v){
  for(int r=0;r<TK;r++){ /* BFS order of tree from r */
    int q[10],h=0,tl=0; unsigned seen=1u<<r; q[tl++]=r; par[r]=-1;
    while(h<tl){int x=q[h++]; for(int y=0;y<TK;y++) if((TA[x]>>y&1)&&!(seen>>y&1)){seen|=1u<<y; par[y]=x; q[tl++]=y;}}
    for(int i=0;i<TK;i++) ord[i]=q[i];
    mp[r]=v; if(ext(1,1u<<v)) return 1;
  }
  return 0;
}
static void load(graph*g,int n){ GN=n; for(int i=0;i<n;i++){unsigned m=0; for(int j=0;j<n;j++) if(ISELEMENT(GRAPHROW(g,i,1),j)) m|=1u<<j; G[i]=m;} }
int prune738(graph*g,int n,int maxn){ if(!tinit) settree(); if(n<TK) return 0; load(g,n); return hasT_through(n-1); }
/* 3-colouring */
static int col[32];
static int rec(int i,int k,const int*o){ if(i==k) return 1; int v=o[i]; int used=0; for(int u=0;u<GN;u++) if((G[v]>>u&1)&&col[u]>=0) used|=1<<col[u];
  int maxc=0; for(int j=0;j<i;j++) if(col[o[j]]+1>maxc) maxc=col[o[j]]+1;
  for(int c=0;c<3&&c<=maxc;c++) if(!(used>>c&1)){col[v]=c; if(rec(i+1,k,o)){col[v]=-1;return 1;}} col[v]=-1; return 0; }
static int col3(void){ int o[32],k=0; unsigned placed=0,rest=(GN==32)?~0u:((1u<<GN)-1);
  while(rest){int b=-1,bs=-1; for(int u=0;u<GN;u++) if(rest>>u&1){int s=__builtin_popcount(G[u]&placed)*64+__builtin_popcount(G[u]); if(s>bs){bs=s;b=u;}} o[k++]=b; placed|=1u<<b; rest&=~(1u<<b);}
  for(int u=0;u<GN;u++) col[u]=-1; return rec(0,k,o); }
static long nall=0,nbad=0;
void out738(FILE*f,graph*g,int n){ load(g,n); nall++; if(!col3()){ nbad++; writeg6(f,g,1,n); fflush(f);} }
void summ738(nauty_counter nout,double cpu){ fprintf(stderr,"generated %ld  not-3-colourable %ld  cpu %.1f\n",nall,nbad,cpu); }
