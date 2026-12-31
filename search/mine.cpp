#include "common.hpp"
#include <fstream>
#include <sstream>
struct A {
    Op op[10]; int spin;
    explicit A(const string& s,int state):spin(2*state){
        int flip=s[7*state+1]=='R'?1:-1;
        for(int i=0;i<10;i++){
            int pos=i*3+i/2;
            op[i]={2*(s[pos+2]-'A'),flip*(s[pos+1]=='R'?1:-1),s[pos]-'0'};
        }
    }
    // Return the next entrance to this looper, facing a single solid block.
    // Tape positions are reflected as needed so its direction is right.
    pair<int,int> run(int n,int m,int N,bool skip=false)const{
        static thread_local unsigned char tbuf[3200004];
        auto t=tbuf+1600000;
        int h=0,l=0,r=n+m,s=spin,prev=-1,blocks=1,ones=m;
        long long sum=1ll*m*(2*n+m+1)/2;
        if(n<0){s=0;r=0;blocks=0;ones=0;sum=0;}
        else memset(t+n+1,1,m);
        pair<int,int> ret={-1,-1};
        int lim=min(1450000,N+max(0,r)+8);
        for(int k=0;k<N;k++){
            int i=s+t[h];
            auto& e=op[i];
            if(k&&i==spin&&prev!=spin&&blocks==1&&sum>1ll*h*ones){
                int f=int((sum-1ll*ones*(ones-1)/2)/ones)-h-1;
                if(!skip || (f>n&&ones<m)){
                    ret={f,ones};break;
                }
            }
            if(!(i&1)&&e.st==s&&((!blocks)||(e.d>0&&h>=r)||(e.d<0&&h<=l))){
                ret={-2,0};break;
            }
            if(t[h]!=e.w){
                int d=e.w?1:-1;
                blocks+=d*(1-int(t[h-1])-int(t[h+1]));
                ones+=d;sum+=h*d;t[h]=e.w;
            }
            prev=i;h+=e.d;s=e.st;l=min(l,h);r=max(r,h);
            if(abs(h)>=lim)break;
        }
        memset(t+l,0,r-l+1);
        return ret;
    }
};
int main(int argc,char**argv){
    if(argc!=4)return 2;
    ifstream in(argv[1]);FILE*out=fopen(argv[2],"w");if(!out||!in)return 1;
    omp_set_num_threads(atoi(argv[3]));
    string line;
    vector<pair<string,int>> rows;
    while(getline(in,line)){
        string tm;char st;
        istringstream f(line);if(f>>tm>>st)rows.emplace_back(tm,st-'A');
    }
    #pragma omp parallel for schedule(dynamic,32)
    for(size_t j=0;j<rows.size();++j){
        auto &row=rows[j];A a(row.first,row.second);int m=13;
        for(bool skip:{false,true}){
            int good=0;
            pair<int,int> d[50];
            for(int n:{8,9,10,11}){
                d[n]=a.run(n,m,768,skip);
                if(d[n].first>n+1&&d[n].second<m&&d[n].second>=m-6)++good;
            }
            if(good<2)continue;
            for(int n=0;n<50;n++)d[n]=a.run(n,m,8192,skip);
            int per=0,num=0;
            for(int b=1;b<=16;++b){
                int u=d[49].first-d[49-b].first;
                if(u<=b)continue;
                bool ok=true;
                for(int n=b+6;n<50;++n){
                    if(d[n].first<0||d[n].first-d[n-b].first!=u||d[n].second!=d[n-b].second){ok=false;break;}
                }
                if(ok){per=b;num=u;break;}
            }
            if(!per)continue;
            string detail;
            for(int k=0;k<per;k++){
                int n=k+per*max(0,(6+per-1-k)/per);
                detail+=" "+to_string(d[n].first-(n/per)*num)+","+to_string(m-d[n].second);
            }
            auto seed=a.run(-1,0,5000);
            fprintf(out,"%s %c %d %d %d %d %d%s\n",row.first.c_str(),'A'+row.second,seed.first,seed.second,int(skip),per,num,detail.c_str());
            break;
        }
    }
    return fclose(out)!=0;
}
