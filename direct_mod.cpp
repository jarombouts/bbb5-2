// c++ -std=c++17 -O3 direct_mod.cpp -o direct_mod
// ./direct_mod residues.bin steps.txt
// This audit checks the raw time modulo three primes, with no GMP,
// no telescoping, and no divide-and-conquer clock. It assumes the
// branch stream checked by the separate integer divisibility proof.
#include <cstdint>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>
using namespace std;
using U = uint64_t;
using Bytes = vector<unsigned char>;
constexpr unsigned next_n[] = {5,7,9,8};
constexpr unsigned spend[] = {2,3,3,2};
constexpr unsigned linear[] = {22,28,32,28};
constexpr unsigned constant[] = {17,27,40,31};

void check(bool valid,const char* why) {
    if (!valid) throw runtime_error(why);
}

U prefix() {
    // All values before the fifth refill fit in 64 bits.
    U n = 0, m = 1, total = 6;
    for (unsigned i=0; i<90; i++) {
        check(n<=161662823 && m>=1,"unexpected prefix");
        if (m==1) {
            total += 4*n+14;
            m=n+3; n=0;
        } else {
            const unsigned r=n%4;
            const U j=n/4;
            U x=5*j+next_n[r];
            U t=5*j*j+linear[r]*j+constant[r];
            if (m==2 && (r==1 || r==2)) {
                // Undo the final single-pair pass. Its input parameter
                // would be x-4. The surviving mark triggers a refill.
                x-=4; t-=2*x+9; m=1;
            } else {
                m-=spend[r];
            }
            n=x;
            total+=t;
        }
    }
    check(n==0 && m==161662823 && total==14519370483392333ULL, "prefix mismatch");
    return total;
}

template<U prime>
void compare(const Bytes& data, U pre, const string& decimal) {
    static_assert(prime<1100000000ULL && prime%2==1);
    // 4^(-1) mod p, since -p*p == -1 mod 4 for p odd.
    constexpr U inv=(1+(4-prime%4)*prime)/4;
    static_assert((4*inv)%prime==1);
    U n=0, t=pre%prime;
    for (unsigned char r:data) {
        const U j=((n+prime-r)*inv)%prime;
        n=(5*j+next_n[r])%prime;
        t=(t+5*j*j+linear[r]*j+constant[r])%prime;
    }
    U supplied=0;
    for (char c:decimal) supplied=(10*supplied+(c-'0'))%prime;
    cout<<"mod "<<prime<<" quadratic "<<t<<" decimal "<<supplied<<'\n';
    check(t==supplied,"clock mismatch");
}

int main(int argc,char**argv) try {
    check(argc==3,"usage: direct_mod residues.bin steps.txt");
    ifstream in(argv[1],ios::binary|ios::ate);
    check(in && in.tellg()==streamoff(64665865),"bad residue file size");
    Bytes data(64665865);
    in.seekg(0);
    check(bool(in.read(reinterpret_cast<char*>(data.data()), data.size())), "residue read failed");
    int budget=161662823;
    for(unsigned char r:data) {
        check(r<=3 && budget>=3,"bad ordinary branch");
        budget-=spend[r];
    }
    check(budget==2,"wrong boundary");
    data.push_back(3); // certified final residue, m=2
    ifstream txt(argv[2]);
    string decimal, extra;
    check(bool(txt>>decimal) && !(txt>>extra) && txt.eof(), "bad decimal file");
    check(decimal.size()==12533543 && decimal.front()!='0',"bad decimal count");
    for(char c:decimal) check('0'<=c && c<='9',"non-digit");
    U pre=prefix();
    compare<998244353>(data,pre,decimal);
    compare<1000000007>(data,pre,decimal);
    compare<1000000009>(data,pre,decimal);
} catch(const exception& e) {
    cerr<<e.what()<<endl;
    return 1;
}
