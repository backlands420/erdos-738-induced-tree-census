/* For each 4-vertex-critical triangle-free graph (graph6 on stdin), list which trees on K vertices
   (K=6..9) occur as induced subgraphs. Output per tree: smallest order of a critical graph with no induced copy + witness. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXT 200
static int K;
static char tcode[10][MAXT][40]; static int ntree[10];
static int tminord[10][MAXT]; static char twit[10][MAXT][64]; static long tcount[10][MAXT][17];
/* canonical code of tree given adjacency masks on k vertices (labels 0..k-1) */
static void rooted(int v,int p,unsigned *adj,int k,char *out){
  char ch[10][40]; int nc=0;
  for(int u=0;u<k;u++) if(u!=p && (adj[v]>>u&1)){ rooted(u,v,adj,k,ch[nc]); nc++; }
  /* sort children */
  for(int i=1;i<nc;i++) for(int j=i;j>0 && strcmp(ch[j-1],ch[j])>0;j--){char t[40];strcpy(t,ch[j]);strcpy(ch[j],ch[j-1]);strcpy(ch[j-1],t);}
  strcpy(out,"("); for(int i=0;i<nc;i++) strcat(out,ch[i]); strcat(out,")");
}
static void canon(unsigned *adj,int k,char *out){
  /* centres by leaf stripping */
  int deg[10]; unsigned alive=(1u<<k)-1; for(int i=0;i<k;i++) deg[i]=__builtin_popcount(adj[i]);
  int rem=k;
  while(rem>2){ unsigned leaves=0; for(int i=0;i<k;i++) if((alive>>i&1)&&deg[i]<=1) leaves|=1u<<i;
    for(int i=0;i<k;i++) if(leaves>>i&1){ alive&=~(1u<<i); rem--; for(int j=0;j<k;j++) if(adj[i]>>j&1) deg[j]--; } }
  int c[2],nc=0; for(int i=0;i<k;i++) if(alive>>i&1) c[nc++]=i;
  if(nc==1){ rooted(c[0],-1,adj,k,out); }
  else { char a[40],b[40]; rooted(c[0],c[1],adj,k,a); rooted(c[1],c[0],adj,k,b);
    if(strcmp(a,b)>0){char t[40];strcpy(t,a);strcpy(a,b);strcpy(b,t);} sprintf(out,"%s|%s",a,b); }
}
static int findtree(int k,const char*c){ for(int i=0;i<ntree[k];i++) if(!strcmp(tcode[k][i],c)) return i; return -1; }
static void gentrees(int k){ /* Pruefer */
  int seq[10]; long tot=1; for(int i=0;i<k-2;i++) tot*=k;
  for(long x=0;x<tot;x++){ long y=x; for(int i=0;i<k-2;i++){seq[i]=y%k;y/=k;}
    int deg[10]; for(int i=0;i<k;i++) deg[i]=1; for(int i=0;i<k-2;i++) deg[seq[i]]++;
    unsigned adj[10]={0};
    for(int i=0;i<k-2;i++){ for(int j=0;j<k;j++) if(deg[j]==1){ adj[j]|=1u<<seq[i]; adj[seq[i]]|=1u<<j; deg[j]--; deg[seq[i]]--; break; } }
    int u=-1,v=-1; for(int j=0;j<k;j++) if(deg[j]==1){ if(u<0) u=j; else v=j; }
    adj[u]|=1u<<v; adj[v]|=1u<<u;
    char c[40]; canon(adj,k,c); if(findtree(k,c)<0){ strcpy(tcode[k][ntree[k]],c); tminord[k][ntree[k]]=999; ntree[k]++; } }
}
static int n; static unsigned A[32];
static int g6read(const char*s){ n=s[0]-63; int bit=0; const char*p=s+1; for(int i=0;i<n;i++) A[i]=0;
  for(int j=1;j<n;j++) for(int i=0;i<j;i++){ int byte=bit/6, off=5-bit%6; int b=((p[byte]-63)>>off)&1; bit++; if(b){A[i]|=1u<<j;A[j]|=1u<<i;} } return n; }
int main(int argc,char**argv){
  int kmin=atoi(argv[1]),kmax=atoi(argv[2]);
  for(int k=kmin;k<=kmax;k++){ gentrees(k); fprintf(stderr,"k=%d trees=%d\n",k,ntree[k]); }
  char line[256]; long ng=0;
  while(fgets(line,sizeof line,stdin)){ line[strcspn(line,"\r\n")]=0; if(!line[0]) continue; g6read(line); ng++;
    for(int k=kmin;k<=kmax;k++){ static char seen[MAXT]; memset(seen,0,sizeof seen);
      /* enumerate k-subsets */
      int idx[16]; for(int i=0;i<k;i++) idx[i]=i;
      while(1){ unsigned S=0; for(int i=0;i<k;i++) S|=1u<<idx[i];
        int e=0; for(int i=0;i<k;i++) e+=__builtin_popcount(A[idx[i]]&S); e/=2;
        if(e==k-1){ /* connected? */ unsigned r=1u<<idx[0],fr=r; while(fr){unsigned nf=0; for(int i=0;i<k;i++) if(fr>>idx[i]&1) nf|=A[idx[i]]&S; nf&=~r; r|=nf; fr=nf;}
          if(r==S){ unsigned adj[10]; for(int i=0;i<k;i++){adj[i]=0; for(int j=0;j<k;j++) if(A[idx[i]]>>idx[j]&1) adj[i]|=1u<<j;}
            char c[40]; canon(adj,k,c); int t=findtree(k,c); if(t<0){fprintf(stderr,"BUG\n");exit(1);} seen[t]=1; } }
        int i=k-1; while(i>=0 && idx[i]==n-k+i) i--; if(i<0) break; idx[i]++; for(int j=i+1;j<k;j++) idx[j]=idx[j-1]+1; }
      for(int t=0;t<ntree[k];t++) if(!seen[t]){ tcount[k][t][n]++; if(n<tminord[k][t]){tminord[k][t]=n; strcpy(twit[k][t],line);} }
    }
  }
  fprintf(stderr,"graphs read %ld\n",ng);
  for(int k=kmin;k<=kmax;k++) for(int t=0;t<ntree[k];t++){ printf("k=%d tree=%s minorder=%d witness=%s counts:",k,tcode[k][t],tminord[k][t]==999?-1:tminord[k][t],twit[k][t]);
    for(int m=11;m<=16;m++) printf(" %ld",tcount[k][t][m]); printf("\n"); }
}
