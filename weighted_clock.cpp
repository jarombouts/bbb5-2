// Fast exact clock for the last large phase of the 1RB0LD machine.
// Input excludes the final round at m=2. Output is unsigned big-endian.
#include <gmpxx.h>
#include <array>
#include <vector>
#include <map>
#include <cstdint>
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <ctime>
using namespace std;
constexpr unsigned B[]={20,23,26,17};
constexpr unsigned P[]={26,29,41,14};
constexpr unsigned Q[]={56,35,32,50};
using U=uint64_t;
struct Block {mpz_class e,p,q;};
map<size_t,mpz_class> cache;
const mpz_class& pow5(size_t n){
    auto it=cache.try_emplace(n);
    if(it.second)mpz_ui_pow_ui(it.first->second.get_mpz_t(),5,n);
    return it.first->second;
}
mpz_class big(U x){
    mpz_class z;
    mpz_import(z.get_mpz_t(),1,1,sizeof(x),0,0,&x);
    return z;
}
// e,p,q encode n_out = (5^k n_in + e)/4^k
// and sum P[r_i]*n_i = (p n_in + q)/4^k.
Block sumblock(const unsigned char*r,size_t k) {
    if(k<=20) {
        U a=1,d=1,e=0,p=0,q=0;
        for(size_t i=0;i<k;i++){
            unsigned s=r[i];
            p=4*(p+P[s]*a);
            q=4*(q+P[s]*e);
            e=5*e+B[s]*d;
            a*=5;d*=4;
        }
        return {big(e),big(p),big(q)};
    }
    size_t u=k/2,v=k-u;
    auto l=sumblock(r,u);
    auto h=sumblock(r+u,v);
    Block z;
    z.e=l.e*pow5(v)+(h.e<<(2*u));
    z.p=(l.p<<(2*v))+h.p*pow5(u);
    z.q=(l.q<<(2*v))+h.p*l.e+(h.q<<(2*u));
    return z;
}
void check(bool yes,const char*why){if(!yes)throw runtime_error(why);}
int main(int argc,char**argv)try{
    check(argc==3||argc==4,"usage: weighted_clock residues.bin clock-be.bin [decimal.txt]");
    ifstream f(argv[1],ios::binary|ios::ate);
    constexpr size_t N=64665865;
    check(f.tellg()==streamoff(N),"wrong residue file size");
    vector<unsigned char> rs(N);
    f.seekg(0);
    check(bool(f.read(reinterpret_cast<char*>(rs.data()),N)),"truncated file");
    U qsum=0;int m=161662823;
    for(unsigned r:rs) {
        check(r<4 && m>=3,"bad residue or budget");
        m-=2+(r==1||r==2);
        qsum+=Q[r];
    }
    check(m==2,"wrong phase remainder");
    auto z=sumblock(rs.data(),N);
    check(mpz_divisible_2exp_p(z.e.get_mpz_t(),2*N),"invalid residue certificate");
    check(mpz_divisible_2exp_p(z.q.get_mpz_t(),2*N),"nonintegral sum");
    mpz_class n=z.e>>(2*N);
    const unsigned r=n.get_ui()%4;
    check(r==0 || r==3,"no spinout");
    mpz_class x=(5*n+B[r])>>2;
    mpz_class sum=(z.q>>(2*N))+P[r]*n;
    qsum+=Q[r];
    mpz_class elapsed=10*(x*x)-sum+big(qsum);
    check(elapsed%18==0,"nonintegral clock");
    mpz_class total=elapsed/18+mpz_class("14519370483392333",10);
    cout<<"final residue "<<r<<" final n bits "<<mpz_sizeinbase(x.get_mpz_t(),2)
        <<" total bits "<<mpz_sizeinbase(total.get_mpz_t(),2)
        <<" mod 1000000007 "<<total%1000000007
        <<" last 40 "<<total%mpz_class("10000000000000000000000000000000000000000")
        <<" cpu seconds "<<double(clock())/CLOCKS_PER_SEC<<endl;
    size_t ct=0;
    vector<unsigned char> bytes((mpz_sizeinbase(total.get_mpz_t(),2)+7)/8);
    mpz_export(bytes.data(),&ct,1,1,1,0,total.get_mpz_t());
    ofstream out(argv[2],ios::binary);
    out.write(reinterpret_cast<char*>(bytes.data()),ct);out.close();
    check(bool(out),"clock output failed");
    auto dec=total.get_str();
    cout<<"decimal digits "<<dec.size()<<" first 40 "<<dec.substr(0,40)
        <<" last 40 "<<dec.substr(dec.size()-40)<<endl;
    if(argc==4){
        ofstream decimal(argv[3]);decimal<<dec<<'\n';decimal.close();
        check(bool(decimal),"decimal output failed");
    }
}catch(const exception&e){cerr<<e.what()<<endl;return 1;}
