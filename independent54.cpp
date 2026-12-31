// Verify a specified number of ordinary steps of the 5/4 recurrence.
// Implements 4g(x) = 5x + {20,23,26,17}[x mod 4].
// No precomputed residue words or trajectories are required.
#include <gmpxx.h>
#include <cstdint>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <iostream>
using namespace std;
struct Verify {
    uint64_t counts[4] = {};
    map<unsigned, mpz_class> powers;
    const mpz_class &power(unsigned k) {
        auto [it, fresh] = powers.try_emplace(k);
        if(fresh) mpz_ui_pow_ui(it->second.get_mpz_t(),5,k);
        return it->second;
    }
    mpz_class advance(mpz_class x,unsigned k) {
        // For k small, propagate the low 2k bits using machine words.
        // Quotient h contributes exactly h * 5^k to the endpoint.
        if(k<=24){
            uint64_t low=mpz_get_ui(x.get_mpz_t())&((uint64_t(1)<<(2*k))-1);
            const unsigned adj[4]={20,23,26,17};
            x>>=2*k;
            for(unsigned i=0;i<k;++i){
                unsigned r=low%4;counts[r]++;
                low=(5*low+adj[r])/4;
            }
            return x*power(k)+low;
        }
        unsigned j=k/2;
        mpz_class lo;
        mpz_fdiv_r_2exp(lo.get_mpz_t(),x.get_mpz_t(),2*j);
        x>>=2*j;
        x=x*power(j)+advance(std::move(lo),j);
        mpz_fdiv_r_2exp(lo.get_mpz_t(),x.get_mpz_t(),2*(k-j));
        x>>=2*(k-j);
        return x*power(k-j)+advance(std::move(lo),k-j);
    }
};
int main(int argc,char **argv){
    static_assert(sizeof(unsigned long)>=8,"Needs 64-bit unsigned long");
    unsigned k=argc>1?std::stoul(argv[1]):64665865;
    Verify solver;
    mpz_class result=solver.advance(0,k);
    auto c=solver.counts;
    int64_t charged=2*k+c[1]+c[2];
    cout<<"iterations "<<k<<"\n";
    for(int i=0;i<4;i++)cout<<"r"<<i<<" "<<c[i]<<"\n";
    cout<<"charged "<<charged<<"\nremaining "<<161662823-charged
        <<"\nendpoint mod4 "<<result%4<<"\nendpoint mod1000000007 "<<result%1000000007
        <<"\nendpoint bits "<<mpz_sizeinbase(result.get_mpz_t(),2)<<"\n";
    if(argc>2){FILE*fp=fopen(argv[2],"wb");assert(fp);mpz_out_raw(fp,result.get_mpz_t());fclose(fp);}
}
