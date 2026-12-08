/* Exhaustive DP on the n x n Hex rhombus, neighbours (+-1,0),(0,+-1),(1,-1),(-1,1).
   digit 0 = unknown, 1 = white, 2 = black.  D-values are sums over completions.
   opt  : optimal query cost
   gmin/gmax : most-pivotal query rule, extreme tie-breaking
   hmin/hmax : random-turn Hex game, mover (black or white) may break ties differently */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
int n,N; uint32_t P3[20];
static int crosses(int blackmask){ /* black left-right crossing */
  int seen=0, front=0;
  for(int y=0;y<n;y++){int b=y*n; if(blackmask>>b&1) front|=1<<b;}
  while(front){ seen|=front; int nf=0;
    for(int i=0;i<N;i++) if(front>>i&1){int x=i%n,y=i/n;
      int dx[6]={1,-1,0,0,1,-1},dy[6]={0,0,1,-1,-1,1};
      for(int k=0;k<6;k++){int xx=x+dx[k],yy=y+dy[k]; if(xx<0||yy<0||xx>=n||yy>=n)continue;
        int j=yy*n+xx; if((blackmask>>j&1)&&!(seen>>j&1)) nf|=1<<j;}}
    front=nf&~seen; }
  for(int y=0;y<n;y++) if(seen>>(y*n+n-1)&1) return 1; return 0; }
int main(int argc,char**argv){ if(argc<2){fprintf(stderr,"usage: rth n   (n = 1..4)\n");return 2;}
  n=atoi(argv[1]); if(n<1||n>4){fprintf(stderr,"n must be 1..4\n");return 2;} N=n*n; P3[0]=1; for(int i=1;i<=N;i++)P3[i]=P3[i-1]*3;
  uint32_t S=P3[N];
  uint32_t *W=malloc(4*(size_t)S),*O=malloc(4*(size_t)S),*G0=malloc(4*(size_t)S),*G1=malloc(4*(size_t)S),*H0=malloc(4*(size_t)S),*H1=malloc(4*(size_t)S);
  if(!W||!O||!G0||!G1||!H0||!H1){fprintf(stderr,"oom\n");return 1;}
  for(int64_t s=(int64_t)S-1;s>=0;s--){
    int dig[20],k=0,free_[20],bm=0; uint32_t t=s;
    for(int i=0;i<N;i++){dig[i]=t%3;t/=3; if(dig[i]==0)free_[k++]=i; else if(dig[i]==2)bm|=1<<i;}
    if(k==0){W[s]=crosses(bm);O[s]=G0[s]=G1[s]=H0[s]=H1[s]=0;continue;}
    uint32_t w=W[s+P3[free_[0]]]+W[s+2*P3[free_[0]]]; W[s]=w;
    if(w==0||w==(1u<<k)){O[s]=G0[s]=G1[s]=H0[s]=H1[s]=0;continue;}
    uint32_t opt=~0u; int64_t maxp=-1;
    for(int j=0;j<k;j++){int i=free_[j]; uint32_t c0=s+P3[i],c1=s+2*P3[i];
      uint32_t v=O[c0]+O[c1]; if(v<opt)opt=v; int64_t p=(int64_t)W[c1]-W[c0]; if(p>maxp)maxp=p;}
    uint32_t g0=~0u,g1=0,hb0=~0u,hb1=0,hw0=~0u,hw1=0;
    for(int j=0;j<k;j++){int i=free_[j]; uint32_t c0=s+P3[i],c1=s+2*P3[i];
      if((int64_t)W[c1]-W[c0]!=maxp)continue;
      uint32_t a=G0[c0]+G0[c1], b=G1[c0]+G1[c1]; if(a<g0)g0=a; if(b>g1)g1=b;
      if(H0[c1]<hb0)hb0=H0[c1]; if(H1[c1]>hb1)hb1=H1[c1];
      if(H0[c0]<hw0)hw0=H0[c0]; if(H1[c0]>hw1)hw1=H1[c0]; }
    uint32_t base=1u<<k; O[s]=base+opt; G0[s]=base+g0; G1[s]=base+g1; H0[s]=base+hb0+hw0; H1[s]=base+hb1+hw1;
  }
  double den=(double)(1u<<N);
  printf("n=%d wins=%u opt=%u (%.6f) gmin=%u (%.6f) gmax=%u (%.6f) game_min=%u (%.6f) game_max=%u (%.6f)\n",n,W[0],O[0],O[0]/den,G0[0],G0[0]/den,G1[0],G1[0]/den,H0[0],H0[0]/den,H1[0],H1[0]/den);
  return 0; }
