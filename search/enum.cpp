// Tree-normal form with a fixed 1RB start. All ten slots reached by
// the given step. Includes candidates with and without a halt substitute.
#include <cstdint>
#include <cstdio>
#include <vector>
#include <algorithm>
#include <string>
#include <cstdlib>
#include <chrono>
#include <omp.h>
using namespace std;
using u=uint64_t;
struct T {
    u l=0,r=0; // r bit 0 under head, l bit 0 immediately to its left
    int s=0; // twice state index
    int slot() const { return s+(r&1); }
    void step(int a) {
        s=(a>>2)*2;
        if(a&2){l=(l<<1)|(a&1);r>>=1;}
        else {r=(r&~u(1))<<1;r|=(a&1)<<1;r|=l&1;l>>=1;}
    }
};
static inline bool connected(const int *a) {
    // All states reached from A. Check each also reaches A.
    int reached=1;
    for(int k=0;k<4;k++){
        int pre=reached;
        for(int s=1;s<5;s++)
            if((reached>>(a[s*2]>>2)&1)||(reached>>(a[s*2+1]>>2)&1))
                reached|=1<<s;
        if(pre==reached)break;
    }
    return reached==31;
}
u pack(const int* a) {
    u v=0;
    for(int i=9;i>=0;--i)v=(v<<5)+a[i];
    return v;
}
struct Node {
    int a[10]; T t;
    int seen=0,num=1,nassign=0,loops=0;
    Node(){fill(a,a+10,-1);}
};
struct Stats {
    u partial[11]{},leaf=0,full=0,scc=0,hits=0;
    void add(const Stats& b){
        for(int i=0;i<11;++i)partial[i]+=b.partial[i];
        leaf+=b.leaf;full+=b.full;scc+=b.scc;hits+=b.hits;
    }
};
int maxstep,mode,limit;
vector<Node> tasks;
struct Worker {
    Stats stats;
    vector<u> todo;
    inline void final(int*a, int i,T t,int loops,int seen){
        int lo=0,hi=20;
        // mode 1 accepts any blank self-loop, 2 requires one writing 1,
        // 3 keeps tables with no blank self-loop, 0 accepts all tables.
        if(!loops && (mode==1||mode==2)){
            if(i&1)return;
            lo=i*2;hi=lo+4;
        }
        for(int v=lo;v<hi;v++){
            bool spin=(!(i&1)&&((v>>2)==i/2));
            if(mode==2&&!loops&&!(v&1))continue;
            if(mode==3&&(loops||spin))continue;
            stats.full++;
            a[i]=v;
            if(!connected(a))continue;
            stats.scc++;
            if(!limit)continue;
            // Keep at most 63 moves on the small exact tape. Look for an
            // actual spinout or simple cycle before enqueuing the table.
            T x=t,b=t;
            int k;
            int bound=min(limit,64-seen);
            for(k=0;k<bound;k++){
                int f=x.slot(),e=a[f];
                if(!(f&1)&&(e>>2)==f/2 && ((e&2)?x.r==0:x.l==0))break;
                x.step(e);
                if(x.s==b.s && x.r==b.r && x.l==b.l)break;
                if((k&(k+1))==0)b=x;
            }
            if(k==bound){stats.hits++;todo.push_back(pack(a));}
        }
        a[i]=-1;
    }
    void visit(int*a,T t,int seen,int num,int nassign,int loops,bool collect){
        if(collect&&nassign==5){
            Node n;copy(a,a+10,n.a);
            n.t=t;n.seen=seen;n.num=num;n.nassign=nassign;n.loops=loops;
            tasks.push_back(n);return;
        }
        int i=t.slot();
        while(a[i]>=0){
            if(seen>=maxstep){stats.partial[nassign]++;return;}
            int d=a[i];
            if(!(i&1)&&(d>>2)==i/2&&((d&2)?!t.r:!t.l))return;
            t.step(d);seen++;i=t.slot();
        }
        if(seen>=maxstep){stats.partial[nassign]++;return;}
        if(nassign==9){
            stats.leaf++;
            final(a,i,t,loops,seen);return;
        }
        int nv=nassign==0?7:0;
        int stop=nassign==0?8:min(5,num+1)*4;
        for(;nv<stop;nv++){
            bool sp=(!(i&1)&&((nv>>2)==i/2));
            if(sp&&mode==3)continue;
            if(sp&&((nv&2)?t.r==0:t.l==0))continue;
            T x=t;x.step(nv);a[i]=nv;
            visit(a,x,seen+1,max(num,(nv>>2)+1),nassign+1,loops+(sp&&(mode!=2||(nv&1))),collect);
        }
        a[i]=-1;
    }
};
int main(int argc,char**argv){
    if(argc!=6){fprintf(stderr,"enum maxstep mode tail threads outfile\n");return 2;}
    maxstep=atoi(argv[1]);mode=atoi(argv[2]);limit=atoi(argv[3]);
    if(maxstep<5||maxstep>64||limit>64||mode<0||mode>3||limit<0)return 2;
    double st=omp_get_wtime();
    omp_set_num_threads(atoi(argv[4]));
    Node start;Worker pre;pre.visit(start.a,start.t,0,1,0,0,true);
    Stats sum=pre.stats;
    fprintf(stderr,"%zu prefixes\n",tasks.size());
    FILE*f=fopen(argv[5],"wb");if(!f)return 1;
    #pragma omp parallel
    {
        Worker w;
        #pragma omp for schedule(dynamic,4)
        for(size_t j=0;j<tasks.size();++j){
            Node n=tasks[j];
            w.visit(n.a,n.t,n.seen,n.num,n.nassign,n.loops,false);
            if(w.todo.size()>16384){
                #pragma omp critical
                { if(fwrite(w.todo.data(),8,w.todo.size(),f)!=w.todo.size())abort(); }
                w.todo.clear();
            }
        }
        #pragma omp critical
        { sum.add(w.stats);if(!w.todo.empty()&&fwrite(w.todo.data(),8,w.todo.size(),f)!=w.todo.size())abort(); }
    }
    if(fclose(f))return 1;
    printf("cutoff %d mode %d tail %d nodes %lu eligible %lu strong %lu survivors %lu wall %.2f\n",maxstep,mode,limit,sum.leaf,sum.full,sum.scc,sum.hits,omp_get_wtime()-st);
    for(int i=0;i<10;i++)printf("timed_out %d %lu\n",i,sum.partial[i]);
}
