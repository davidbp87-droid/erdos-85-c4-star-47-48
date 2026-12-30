#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
static int N; static int TGT=7; static uint64_t adj[64]; static int deg_[64];
static uint64_t rngs;
static uint64_t rnd(void){rngs^=rngs<<13;rngs^=rngs>>7;rngs^=rngs<<17;return rngs;}
static int pop(uint64_t x){return __builtin_popcountll(x);}
#define WD 10
#define WC 3
static long pen_deg(int d){int a=TGT-d; return a>0?WD*a:0;}
static long penalty(void){long p=0;for(int i=0;i<N;i++)p+=pen_deg(deg_[i]);
 for(int i=0;i<N;i++)for(int j=i+1;j<N;j++){int c=pop(adj[i]&adj[j]);p+=WC*c*(c-1)/2;}return p;}
static long delta_flip(int i,int j){
 int add=!(adj[i]>>j&1); long d=0;
 d+=pen_deg(deg_[i]+(add?1:-1))-pen_deg(deg_[i]);
 d+=pen_deg(deg_[j]+(add?1:-1))-pen_deg(deg_[j]);
 for(int k=0;k<N;k++){if(k==i||k==j)continue;
   int c=pop(adj[i]&adj[k]); int c2=c+(add?((adj[j]>>k)&1):-((adj[j]>>k)&1));
   d+=WC*(c2*(c2-1)-c*(c-1))/2;
   c=pop(adj[j]&adj[k]); c2=c+(add?((adj[i]>>k)&1):-((adj[i]>>k)&1));
   d+=WC*(c2*(c2-1)-c*(c-1))/2;}
 return d;}
static void flip(int i,int j){if(adj[i]>>j&1){adj[i]&=~(1ULL<<j);adj[j]&=~(1ULL<<i);deg_[i]--;deg_[j]--;}
 else{adj[i]|=1ULL<<j;adj[j]|=1ULL<<i;deg_[i]++;deg_[j]++;}}
int main(int argc,char**argv){
 N=atoi(argv[1]); long steps=atol(argv[2]); rngs=strtoull(argv[3],0,10)|1; int mode=atoi(argv[4]); if(argc>5)TGT=atoi(argv[5]);
 memset(adj,0,sizeof adj);
 if(mode==0){int pts[57][3],np=0;
  for(int x=0;x<7;x++)for(int y=0;y<7;y++){pts[np][0]=1;pts[np][1]=x;pts[np][2]=y;np++;}
  for(int y=0;y<7;y++){pts[np][0]=0;pts[np][1]=1;pts[np][2]=y;np++;}
  pts[np][0]=0;pts[np][1]=0;pts[np][2]=1;np++;
  int idx[57];for(int i=0;i<57;i++)idx[i]=i;
  for(int i=56;i>0;i--){int j=rnd()%(i+1);int t=idx[i];idx[i]=idx[j];idx[j]=t;}
  for(int a=0;a<N;a++)for(int b=a+1;b<N;b++){int*p=pts[idx[a]],*q=pts[idx[b]];
   if((p[0]*q[0]+p[1]*q[1]+p[2]*q[2])%7==0){adj[a]|=1ULL<<b;adj[b]|=1ULL<<a;}}
 }else for(int a=0;a<N;a++)for(int b=a+1;b<N;b++)if(rnd()%100<14){adj[a]|=1ULL<<b;adj[b]|=1ULL<<a;}
 for(int i=0;i<N;i++)deg_[i]=pop(adj[i]);
 long cur=penalty(),best=cur;uint64_t badj[64];memcpy(badj,adj,sizeof adj);
 printf("init %ld\n",cur);
 for(long s=0;s<steps;s++){
  double frac=(double)s/steps;
  double T=3.0*pow(0.01/3.0,frac);
  int i,j;
  int r=rnd()%100;
  if(r<55){ // pick deficient vertex
    int def[64],nd=0; for(int v=0;v<N;v++)if(deg_[v]<TGT)def[nd++]=v;
    if(nd){i=def[rnd()%nd]; j=rnd()%N;} else {i=rnd()%N;j=rnd()%N;}
  }else if(r<85){ // pick a C4 edge: random pair with >=2 common
    i=rnd()%N;j=rnd()%N;
    for(int t=0;t<20;t++){int a=rnd()%N,b=rnd()%N;uint64_t cm=adj[a]&adj[b];
      if(pop(cm)>=2){int c1=__builtin_ctzll(cm);cm&=cm-1;int c2=__builtin_ctzll(cm);
        int e=rnd()%4; if(e==0){i=a;j=c1;}else if(e==1){i=c1;j=b;}else if(e==2){i=b;j=c2;}else{i=c2;j=a;} break;}}
  }else{i=rnd()%N;j=rnd()%N;}
  if(i==j)continue;
  long d=delta_flip(i,j);
  if(d<=0||(rnd()%1000000)/1e6<exp(-d/T)){flip(i,j);cur+=d;
   if(cur<best){best=cur;memcpy(badj,adj,sizeof adj);printf("step %ld pen %ld\n",s,best);fflush(stdout);if(!best)break;}}
 }
 printf("BEST %ld\n",best);memcpy(adj,badj,sizeof adj);
 for(int i=0;i<N;i++){deg_[i]=pop(adj[i]);printf("%d deg %d:",i,deg_[i]);for(int j=0;j<N;j++)if(adj[i]>>j&1)printf(" %d",j);printf("\n");}
 return best?1:0;}
