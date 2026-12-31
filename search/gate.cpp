// Screen for multiple entries into a blank self-loop facing a single
// contiguous block, and separately for long-growing sweeps of either bit.
#include "common.hpp"
struct Series{
    int len=0,m=0,run=0,up=0,good=0,falls=0,entries=0,drops=0,longest=0;
    void hit(int x,int y){
        if(y!=m&&x!=len&&x>1&&len>1)++entries;
        if(x>len&&y<m&&x>=3){
            ++drops;
            if(m-y<=5){
                ++falls;
                if(x*8>=len*9)++good;
            }
        }
        if(x>len+1&&len>=2&&x*8>=len*9)run++;else run=0;
        up=max(run,up);longest=max(longest,x);len=x;m=y;
    }
};
struct Scan {
    vector<unsigned char> tape;
    int N;
    Scan(int n):tape(2*n+7),N(n){}
    void examine(u p,FILE* out){
        TM tm(p);int h=0,s=0,m=0,blocks=0,prev=-1,start=0,budget=0,simple=0;
        unsigned char*t=tape.data()+N+2;
        Series stats[5];
        int l=0,r=0,mask=0;
        for(int k=0;k<N;++k){
            int i=s+t[h];const Op &a=tm.a[i];
            if(i!=prev){
                if(simple)stats[prev>>1].hit(k-start,budget);
                start=k;budget=m;
                simple=(!(i&1)&&a.st==s&&blocks==1);
                prev=i;
            }
            if(t[h]!=a.w){
                int diff=a.w?1:-1;
                blocks+=diff*(1-int(t[h-1])-int(t[h+1]));
                m+=diff;t[h]=a.w;
            }
            s=a.st;h+=a.d;l=min(h,l);r=max(h,r);
            if(k>=N/2)mask|=1<<i;
            if(abs(h)>N/2+8)break;
        }
        memset(t+l,0,r-l+1);
        for(int i=0;i<5;i++){
            Series &x=stats[i];
            if((x.entries>=2&&x.drops>=1&&x.longest>=6)||x.good>=2||x.up>=3)
                fprintf(out,"%s %c %d %d %d %d %d %d %d\n",tm.name().c_str(),'A'+i,x.entries,x.longest,x.drops,x.falls,x.good,x.up,mask);
        }
    }
};
int main(int argc,char**argv){
    if(argc!=5)return 2;
    int N=atoi(argv[1]);omp_set_num_threads(atoi(argv[2]));
    FILE*in=fopen(argv[3],"rb");FILE*out=fopen(argv[4],"w");if(!in||!out)return 1;
    double st=omp_get_wtime();
    #pragma omp parallel
    {
        Scan worker(N);vector<u> buf(2048);
        while(true){
            auto n=fread(buf.data(),8,buf.size(),in);if(!n)break;
            for(size_t j=0;j<n;j++)worker.examine(buf[j],out);
        }
    }
    if(ferror(in)||fclose(out))return 1;
    printf("limit %d wall %.2f\n",N,omp_get_wtime()-st);
}
