// Small verifier for the lower bound. No generator or clock code required.
// Read 4 consecutive residues per byte, least significant pair first.
#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <vector>
#include <gmpxx.h>

constexpr unsigned N=64665865;
std::vector<unsigned char> word((N+3)/4);
unsigned r(unsigned i) {return (word.at(i/4)>>(2*(i%4)))&3;}
std::map<unsigned,mpz_class> power;
mpz_class numerator(unsigned start,unsigned len) {
    // Recurrence 4n' = 5n + b[r]. Starting n is zero.
    constexpr long b[]={20,23,26,17};
    if(len<=16) {
        static_assert(sizeof(long)>=8,"64-bit long required");
        long z=0;
        for(unsigned j=0;j<len;j++)z=5*z+(b[r(start+j)]<<(2*j));
        return z; // <= 26 * (5^16 - 4^16)
    }
    unsigned h=len/2,k=len-h;
    if(!power.count(k))mpz_ui_pow_ui(power[k].get_mpz_t(),5,k);
    mpz_class lo=numerator(start,h), hi=numerator(start+h,k);
    return lo*power.at(k)+(hi<<(2*h));
}
int main(int argc,char**argv){
    if(argc!=2)return 2;
    std::ifstream in(argv[1],std::ios::binary);
    if(!in.read(reinterpret_cast<char*>(word.data()),word.size())||
       in.peek()!=EOF||word.back()>3)return 1;
    long m=161662823;
    for(unsigned i=0;i<N;i++){
        if(m<3)return 1;
        m-=2+(r(i)==1||r(i)==2);
    }
    if(m!=2)return 1;
    const mpz_class v=numerator(0,N);
    // All low 2N bits must vanish. The next two must be 11.
    if(!mpz_divisible_2exp_p(v.get_mpz_t(),2*N))return 1;
    const mpz_class n=v>>(2*N);
    if(n%4!=3)return 1;
    // The last two rounds both take the r=3 branch, so their
    // individual costs are just 5q^2+28q+31 for input 4q+3.
    if(r(N-1)!=3 || (4*n-17)%5!=0)return 1;
    const mpz_class prev=(4*n-17)/5;
    if(prev<0 || prev%4!=3)return 1;
    const mpz_class q=n/4, p=prev/4;
    const mpz_class t=5*(q*q+p*p)+28*(q+p)+62;
    mpz_class threshold;
    mpz_ui_pow_ui(threshold.get_mpz_t(),10,12533542);
    if(t<=threshold)return 1;
    std::cout<<"valid word, remaining m = 2, n mod 4 = 3, n bits = "
        <<mpz_sizeinbase(n.get_mpz_t(),2)<<"\n";
    std::cout<<"last two rounds alone > 10^12533542, then only E0 forever\n";
}
