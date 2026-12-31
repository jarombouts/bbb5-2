// Independent exact raw step count for 1RB0LD_0LC0LB_0RE0RD_1LB1LA_1RE1RA.
// c++ -std=c++17 -O3 exact_clock.cpp -lgmpxx -lgmp -o exact_clock
// ./exact_clock [output.txt]
#include <gmpxx.h>
#include <array>
#include <climits>
#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
using namespace std;
static_assert(sizeof(long)*CHAR_BIT >= 64,"Requires a 64-bit long.");
using U = unsigned long;
constexpr long K[4]={26,29,41,14}, L[4]={56,35,32,50};
constexpr U C[4]={5,7,9,8}, D[4]={2,3,3,2};
void check(bool ok, const char* message){if(!ok) throw logic_error(message);}

map<U,mpz_class> cache;
const mpz_class& power(U k){
    auto [it,novel]=cache.try_emplace(k);
    if(novel) mpz_ui_pow_ui(it->second.get_mpz_t(),5,k);
    return it->second;
}

// For input z + 4^t h, with 0<=z<4^t, return the block's output
// n + 5^t h and its sum of (L[r] - K[r]*x) as s - w*h.
// The digits depend on z alone, hence this is exact for every h>=0.
struct Block {mpz_class n,s,w;};
struct Run {
    U budget=161662823;
    array<U,4> count{};
    Block block(const mpz_class& z, U t){
        if(t<=20) {
            // 5^20 < 10^14. Since C<=9, n<5^20+36*(5/4)^20
            // and both |s| and w are < 2*10^16 for all leaf blocks.
            long n=z.get_si(), s=0, w=0, five=1;
            for(U i=0;i<t;i++){
                check(budget>=3,"early stop");
                int r=int(n&3);
                count[r]++;
                budget-=D[r];
                s+=L[r]-K[r]*n;
                w=4*(w+K[r]*five);
                n=5*(n/4)+C[r];
                five*=5;
            }
            return {n,s,w};
        }
        U u=t/2, v=t-u;
        mpz_class low,high;
        mpz_fdiv_r_2exp(low.get_mpz_t(),z.get_mpz_t(),2*u);
        Block a=block(low,u);
        high=z>>(2*u);
        a.n+=power(u)*high;
        a.s-=a.w*high;
        mpz_fdiv_r_2exp(low.get_mpz_t(),a.n.get_mpz_t(),2*v);
        Block b=block(low,v);
        high=a.n>>(2*v);
        b.n+=power(v)*high;
        b.s+=a.s-b.w*high;
        b.w=b.w*power(u)+(a.w<<(2*v));
        return b;
    }
};

// Direct earlier phases. Use generic pair-pass counts instead of the
// telescoping identity, as a cross-check on that identity.
mpz_class early() {
    U n=0,m=1,t=0;
    mpz_class time=6;
    while(m!=161662823) {
        check(t++<1000,"previous phases failed");
        if(m==1) {
            time+=4*n+14; m=n+3; n=0; continue;
        }
        U a=(n&1)?3:0, b=n/2+((n&1)?1:2);
        time+=2*n+8+2*(n&1);
        m-=2;
        U p=b/2+(m>0 && (b&1));
        time+=p*(2*a+9+5*(p-1));
        n=a+5*(b/2);
        if(b&1) {
            if(m>0) {n+=4; --m;} else m=1;
        }
        check(m!=0,"unexpected early spinout");
    }
    check(n==0,"wrong big-phase seed");
    cout<<"earlier transitions "<<t<<" elapsed "<<time<<endl;
    return time;
}
int main(int argc, char** argv) try {
    auto t0=early();
    Run r;
    constexpr U rounds=64665865;
    Block end=r.block(0,rounds);
    check(r.budget==2 && (end.n%4)==3,"unexpected final branch");
    check(mpz_sizeinbase(end.n.get_mpz_t(),2)==20817764,"unexpected bit length");
    cout<<"n mod 1000000007 "<<end.n%1000000007<<" counts";
    for(auto count:r.count) cout<<" "<<count;
    cout<<endl;
    mpz_class x=5*(end.n/4)+8;
    mpz_class numerator=10*x*x+end.s+L[3]-K[3]*end.n;
    check(numerator % 18 == 0,"nonintegral time");
    mpz_class total=t0+numerator/18;
    cout<<"time mod 1000000007 "<<total%1000000007<<" bits "
        <<mpz_sizeinbase(total.get_mpz_t(),2)<<endl;
    auto digits=total.get_str();
    cout<<"digits "<<digits.size()<<" first "<<digits.substr(0,48)
        <<" last "<<digits.substr(digits.size()-48)<<endl;
    if(argc>1) {
        ofstream os(argv[1]);
        os<<digits<<'\n'; os.close();
        check(bool(os),"output failed");
    }
    return 0;
} catch(const exception& e) {cerr<<e.what()<<endl; return 1;}
