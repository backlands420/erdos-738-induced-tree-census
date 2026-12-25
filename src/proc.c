/* OUTPROC for geng: keep 4-vertex-critical (non-3-colourable, every vertex-deleted subgraph 3-colourable) graphs */
#include "gtools.h"
static unsigned adjm[32]; static int N; static int col[32]; static int order_[32];
static long cnt_all=0,cnt_nc=0,cnt_crit=0;
static int rec(int i,int n,unsigned alive,const int*ord){
  if(i==n) return 1; int v=ord[i]; if(!((alive>>v)&1)) return rec(i+1,n,alive,ord);
  int used=0; unsigned nb=adjm[v]&alive;
  for(int u=0;u<N;u++) if((nb>>u)&1 && col[u]>=0) used|=1<<col[u];
  int maxc=0; for(int j=0;j<i;j++){int w=ord[j]; if(((alive>>w)&1)&&col[w]+1>maxc) maxc=col[w]+1;}
  for(int c=0;c<3 && c<=maxc;c++) if(!((used>>c)&1)){col[v]=c; if(rec(i+1,n,alive,ord)){col[v]=-1;return 1;} }
  col[v]=-1; return 0;
}
static int col3(unsigned alive){ /* order: BFS-like greedy by max neighbours among placed */
  int ord[32],k=0; unsigned placed=0,rest=alive;
  while(rest){ int best=-1,bs=-1; for(int u=0;u<N;u++) if((rest>>u)&1){int s=__builtin_popcount(adjm[u]&placed)*64+__builtin_popcount(adjm[u]&alive); if(s>bs){bs=s;best=u;}}
    ord[k++]=best; placed|=1u<<best; rest&=~(1u<<best);}
  for(int u=0;u<N;u++) col[u]=-1;
  return rec(0,k,alive,ord);
}
void proc738(FILE *f, graph *g, int n){
  N=n; cnt_all++;
  for(int i=0;i<n;i++){ unsigned m=0; for(int j=0;j<n;j++) if(ISELEMENT(GRAPHROW(g,i,1),j)) m|=1u<<j; adjm[i]=m; }
  unsigned all=(n==32)?0xffffffffu:((1u<<n)-1);
  if(col3(all)) return;
  cnt_nc++;
  for(int v=0;v<n;v++) if(!col3(all&~(1u<<v))) return;
  cnt_crit++;
  writeg6(f,g,1,n);
}
void report738(void){ fprintf(stderr,"all %ld noncol3 %ld vcrit %ld\n",cnt_all,cnt_nc,cnt_crit); }
void summ738(nauty_counter nout,double cpu){ report738(); }
