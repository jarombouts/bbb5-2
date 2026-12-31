// Remove exact cycles, shifts with matching future half-tape, and spinouts.
// Binary input and output: same 5-bit packed tables as enum.cpp.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include <omp.h>
using namespace std;
using u=uint64_t;
struct Op{int s,d;unsigned char w;};
int screen(u p,int N,unsigned char *t,unsigned char *b){
    Op a[10];for(int i=0;i<10;i++,p>>=5)a[i]={int((p>>2)&7)*2,int(p&2)-1,(unsigned char)(p&1)};
    int s=0,h=0,L=0,R=0;
    int ls=0,lh=0,lo=0,hi=0;
    // Both tapes start blank. Only the interval between the leftmost and
    // rightmost visited cells needs copying and clearing.
    t[0]=b[0]=0;
    int cutoff=1,ret=0;
    for(int k=0;k<N;++k){
        Op f=a[s+t[h]];
        if(f.s==s && !t[h] && (f.d==1?h==R:h==L)){ret=1;break;}
        t[h]=f.w;
        h+=f.d;s=f.s;
        lo=min(lo,h);hi=max(hi,h);
        L=min(L,h);R=max(R,h);
        if(s==ls){
            int d=h-lh;
            // [lo,hi] was read. For d>0, require [lo,+inf)
            // matches on translation. For d<0 use the opposite half.
            int from=d<0?L:lo;
            int to=d>0?R:hi;
            // For d>0 the rightmost comparisons on t may use fresh blanks.
            if(!memcmp(b+from,t+from+d,to-from+1)){ret=d?3:2;break;}
        }
        if(k+1==cutoff){
            cutoff*=2;lo=hi=h;ls=s;lh=h;
            memcpy(b+L,t+L,R-L+1);
        }
    }
    memset(t+L,0,R-L+1);memset(b+L,0,R-L+1);
    return ret;
}
int main(int argc,char**argv){
    if(argc!=5)return 2;
    int limit=atoi(argv[1]);omp_set_num_threads(atoi(argv[2]));
    if(limit<1||limit>1000000)return 2;
    FILE*in=fopen(argv[3],"rb");FILE*out=fopen(argv[4],"wb");if(!in||!out)return 1;
    double st=omp_get_wtime();
    u counts[4]{};
    #pragma omp parallel
    {
        vector<unsigned char> t(4*limit+5),b(t.size());
        vector<u> inbuf(1<<15),outbuf(inbuf.size());
        u ct[4]{};
        while(true){
            size_t n=fread(inbuf.data(),sizeof(u),inbuf.size(),in);if(!n)break;
            size_t m=0;
            for(size_t i=0;i<n;++i){
                int r=screen(inbuf[i],limit,t.data()+2*limit+1,b.data()+2*limit+1);
                ++ct[r];if(!r)outbuf[m++]=inbuf[i];
            }
            if(fwrite(outbuf.data(),sizeof(u),m,out)!=m)abort();
        }
        #pragma omp critical
        {for(int j=0;j<4;++j)counts[j]+=ct[j];}
    }
    if(ferror(in)||fclose(out))return 1;
    fclose(in);printf("limit %d survivors %lu spin %lu cycle %lu shift %lu wall %.2f\n",limit,counts[0],counts[1],counts[2],counts[3],omp_get_wtime()-st);
}
