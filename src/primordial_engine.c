#include <stdint.h>
#define N 65536
static uint8_t world[N*64], tape[128], capped[N];
static uint16_t last[N], writes[N];
static uint32_t rng, w,h,n; static uint64_t pairs,ops,mutations,swaps;
static uint32_t rand32(void){uint32_t x=rng;x^=x<<13;x^=x>>17;x^=x<<5;return rng=x;}
static int run(uint8_t *t,int budget,int *cap){int a=0,b=0,pc=0,count=0,steps=0;while(pc>=0&&pc<128&&steps<budget){steps++;int c=t[pc],d=0;switch(c){case '<':a=(a-1)&127;break;case '>':a=(a+1)&127;break;case '{':b=(b-1)&127;break;case '}':b=(b+1)&127;break;case '+':t[a]++;break;case '-':t[a]--;break;case '.':t[b]=t[a];break;case ',':t[a]=t[b];break;case '[':if(t[a]==0){d=1;while(++pc<128&&d){if(t[pc]=='[')d++;else if(t[pc]==']')d--;if(!d)break;} }break;case ']':if(t[a]!=0){d=1;while(--pc>=0&&d){if(t[pc]==']')d++;else if(t[pc]=='[')d--;if(!d)break;}if(d)pc=-2;}break;default:pc++;continue;}count++;pc++;}*cap=(steps==budget&&pc>=0&&pc<128);return count;}
__attribute__((export_name("init"))) void init(uint32_t width,uint32_t height,uint32_t seed,int alphabet){w=width;h=height;n=w*h;rng=seed?seed:1;pairs=ops=mutations=swaps=0;const char *chars="<>+-.,{}[]";for(uint32_t i=0;i<n;i++){last[i]=writes[i]=capped[i]=0;for(int j=0;j<64;j++){uint32_t r=rand32();world[i*64+j]=alphabet?((r%11==10)?0:chars[r%11]):(uint8_t)r;}}}
__attribute__((export_name("step"))) void step(int count,int radius,int swapppm,int mutppm,int budget,int global){for(int k=0;k<count;k++){uint32_t a=rand32()%n,b; if(global){do{b=rand32()%n;}while(b==a);}else{int dx,dy;do{dx=(int)(rand32()%(2*radius+1))-radius;dy=(int)(rand32()%(2*radius+1))-radius;}while(!dx&&!dy);b=((a/w+h+dy)%h)*w+(a%w+w+dx)%w;}uint8_t *A=world+a*64,*B=world+b*64;for(int j=0;j<64;j++){tape[j]=A[j];tape[j+64]=B[j];}int cap=0,c=run(tape,budget,&cap);ops+=c;pairs++;int wa=0,wb=0;for(int j=0;j<64;j++){wa+=A[j]!=tape[j];wb+=B[j]!=tape[j+64];}int sw=rand32()%1000000<(uint32_t)swapppm;if(sw)swaps++;for(int j=0;j<64;j++){A[j]=tape[j+(sw?64:0)];B[j]=tape[j+(sw?0:64)];}last[a]=last[b]=c;capped[a]=capped[b]=cap;writes[a]=sw?wb:wa;writes[b]=sw?wa:wb;
// Exact independent per-byte mutation, with efficient geometric approximation avoided: sample each of the 128 output bytes.
if(mutppm)for(int j=0;j<128;j++)if(rand32()%1000000<(uint32_t)mutppm){(j<64?A:B)[j&63]=(uint8_t)rand32();mutations++;}
}}
__attribute__((export_name("world"))) uint8_t* getworld(){return world;}
__attribute__((export_name("last"))) uint16_t* getlast(){return last;}
__attribute__((export_name("writes"))) uint16_t* getwrites(){return writes;}
__attribute__((export_name("capped"))) uint8_t* getcapped(){return capped;}
__attribute__((export_name("pairs"))) double getpairs(){return (double)pairs;}
__attribute__((export_name("ops"))) double getops(){return (double)ops;}
__attribute__((export_name("mutations"))) double getmutations(){return (double)mutations;}
__attribute__((export_name("swaps"))) double getswaps(){return (double)swaps;}
__attribute__((export_name("test"))) int test(uint8_t *p,int budget){int cap;return run(p,budget,&cap);}
