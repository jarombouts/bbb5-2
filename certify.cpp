// Verify a proposed residue word with exact integer arithmetic, and compute
// the raw clock by telescoping. This checker shares no code with generate.cpp.
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
#include <gmpxx.h>
using namespace std;

using Word = vector<unsigned char>;
static constexpr unsigned N=64665865;
static constexpr unsigned budget=161662823;
static void check(bool b, const char* text) { if(!b)throw runtime_error(text); }
struct Transfer { mpz_class K,P,Q; };
struct Certificate {
    // 4y=5x+a[r].  36*clock - 20*(y^2-x^2) = A[r]*x + B[r].
    static constexpr long a[4]={20,23,26,17};
    static constexpr long A[4]={-52,-58,-82,-28};
    static constexpr long B[4]={112,70,64,100};
    map<unsigned,mpz_class> cache;
    const mpz_class &five(unsigned k){
        auto it=cache.try_emplace(k);
        if(it.second)mpz_ui_pow_ui(it.first->second.get_mpz_t(),5,k);
        return it.first->second;
    }
    Transfer combine(const unsigned char* w, unsigned t) {
        if(t<=16){
            // Magnitudes bounded by 10000*5^16 < 2^51.
            static_assert(sizeof(long)>=8,"64-bit long required");
            long K=0,P=0,Q=0,d=1,f=1;
            for(unsigned j=0;j<t;j++) {
                const unsigned r=w[j];
                Q=4*(Q+A[r]*K+B[r]*d);
                P=4*(P+A[r]*f);
                K=5*K+a[r]*d;
                d*=4;f*=5;
            }
            return {mpz_class(K),mpz_class(P),mpz_class(Q)};
        }
        unsigned h=t/2, k=t-h;
        auto l=combine(w,h);
        auto r=combine(w+h,k);
        Transfer v;
        v.Q=(l.Q<<(2*k)) + r.P*l.K + (r.Q<<(2*h));
        v.K=five(k)*l.K + (r.K<<(2*h));
        v.P=(l.P<<(2*k)) + five(h)*r.P;
        return v;
    }
};
// Exact small prefix up to the final refill, from the pair-clearing rules.
// This also handles the very last (m=2) macro step at arbitrary size.
static mpz_class ordinary(mpz_class& n, long& m) {
    check(m>=1,"bad budget");
    if(m==1) {
        check(n<=1000000000,"unexpected early refill");
        m=n.get_si()+3;
        mpz_class t=4*n+14; n=0; return t;
    }
    const int odd=mpz_odd_p(n.get_mpz_t())?1:0;
    const int a=3*odd;
    const mpz_class b=(n>>1)+(2-odd);
    const int r=mpz_odd_p(b.get_mpz_t())?1:0;
    const mpz_class q=b>>1;
    const mpz_class p=q+(m>2?r:0);
    mpz_class cost=2*n+8+2*odd+p*(2*a+9+5*(p-1));
    n=a+5*q+(m>2?4*r:0);
    m=m>2?m-2-r:r;
    return cost;
}
static mpz_class exact(const Word& w) {
    mpz_class n=0,s=6; long m=1;
    for(int i=1;i<=90;i++){
        s+=ordinary(n,m);
        if(n==0)cout<<"prefix "<<i<<" G(0,"<<m<<") clock "<<s<<'\n';
    }
    check(n==0&&m==budget,"bad checkpoint");
    long cnt[4]={};
    for(unsigned char r:w){
        check(r<=3,"non-residue digit");
        check(m>=3,"early boundary");
        ++cnt[r];m-=(r==0||r==3)?2:3;
    }
    check(m==2,"wrong phase end");
    cout<<"residue counts";for(long f:cnt)cout<<' '<<f;cout<<endl;
    Certificate ca;
    auto v=ca.combine(w.data(),w.size());
    const unsigned shift=2*w.size();
    check(mpz_divisible_2exp_p(v.K.get_mpz_t(),shift),"invalid residue certificate");
    check(mpz_divisible_2exp_p(v.Q.get_mpz_t(),shift),"nonintegral clock transfer");
    n=v.K>>shift;
    check((n%4)==3,"wrong final branch");
    cout<<"penultimate n bits "<<mpz_sizeinbase(n.get_mpz_t(),2)<<", mod 4 "<<(n%4)
        <<", mod 1000000007 "<<(n%1000000007)<<endl;
    mpz_class pay=20*n*n+(v.Q>>shift);
    check(pay>0 && pay%36==0,"bad physical time");
    s+=pay/36;
    s+=ordinary(n,m);
    check(m==0,"spinout not reached");
    check(s>(mpz_class(1)<<41600000),"stated lower bound fails");
    return s;
}
int main(int argc,char**argv) try {
    if(argc!=3){cerr<<"usage: certify residues.bin steps.txt\n";return 2;}
    ifstream in(argv[1],ios::binary|ios::ate);
    check(in && in.tellg()==streamoff(N),"wrong file length");
    Word w(N);in.seekg(0);
    check(bool(in.read(reinterpret_cast<char*>(w.data()),N)),"read failed");
    mpz_class s=exact(w);
    auto digits=s.get_str();
    cout<<"clock bits "<<mpz_sizeinbase(s.get_mpz_t(),2)<<" digits "<<digits.size()
        <<", mod 1000000007 "<<s%1000000007<<endl;
    cout<<digits.substr(0,50)<<"..."<<digits.substr(digits.size()-50)<<endl;
    ofstream out(argv[2],ios::binary);
    out<<digits<<'\n';out.close();check(bool(out),"write failed");
    return 0;
} catch(const exception& e){cerr<<e.what()<<endl;return 1;}
