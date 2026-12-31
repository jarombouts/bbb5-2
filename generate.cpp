// Emit the itinerary of the large phase, one residue in 0..3 per byte.
// This is an untrusted generator. The independent verification uses only
// the residue file, the recurrence and its claimed start and end conditions.
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <stdexcept>
#include <vector>
#include <gmpxx.h>

using namespace std;
struct Generator {
    static constexpr int c[4] = {5,7,9,8};
    vector<unsigned char> residues;
    int64_t left=161662823;
    mpz_class pow5[24];

    Generator(){
        residues.reserve(81000000);
        mpz_ui_pow_ui(pow5[0].get_mpz_t(),5,16);
        for(int i=1;i<=22;i++)pow5[i]=pow5[i-1]*pow5[i-1];
    }
    // Process a full block of h = 16*2^j rounds, unless the budget hits
    // 0,1,2. Input n < 4^h. On early exit its return value is unused.
    mpz_class emit(const mpz_class &n, int j) {
        if(j==0) {
            uint64_t x=n.get_ui();
            // x < (2^32+36)*(5/4)^16 < 2^38 throughout.
            for(int i=0;i<16;++i){
                unsigned r=x&3;
                residues.push_back(r);
                left -= (r==0||r==3) ? 2 : 3;
                if(left<3)return 0;
                x=5*(x>>2)+c[r];
            }
            mpz_class val;
            mpz_import(val.get_mpz_t(),1,1,sizeof(x),0,0,&x);
            return val;
        }
        int bits=16<<j; // half of h, measured in 2-bit digits
        mpz_class low,mid,high;
        mpz_fdiv_r_2exp(low.get_mpz_t(),n.get_mpz_t(),bits);
        mid=emit(low,j-1);
        if(left<3)return 0;
        high=n>>bits;
        mid+=high*pow5[j-1];
        mpz_fdiv_r_2exp(low.get_mpz_t(),mid.get_mpz_t(),bits);
        high=mid>>bits;
        mpz_class last=emit(low,j-1);
        if(left<3)return 0;
        last+=high*pow5[j-1];
        return last;
    }
};
int main(int argc,char**argv){
    if(argc!=2){cerr<<"usage: generate residues.bin\n";return 2;}
    Generator g; g.emit(0,23);
    if(g.left<0||g.left>2)return 1;
    FILE* f=fopen(argv[1],"wb");
    if(!f||fwrite(g.residues.data(),1,g.residues.size(),f)!=g.residues.size()||fclose(f))return 1;
    cout<<"residues "<<g.residues.size()<<", remaining budget "<<g.left<<endl;
}
