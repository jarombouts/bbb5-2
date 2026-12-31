// A standalone BBB(5,2) lower-bound check. No input files or search code.
// c++ -O3 -std=c++17 BBB5-check.cpp -lgmpxx -lgmp -o check5 && ./check5
//
// Machine 1RB0LD_0LC0LB_0RE0RD_1LB1LA_1RE1RA, marked instruction C0.
// Start in A on a two-way blank tape. G(n,m) means [E0] 0^n 1^m.
// Unshown cells are blank. Each token below is an input state and bit.
//
// A0 B0 C1 D0 B0 C0 reaches G(0,1). At G(n,0), E0 repeats forever.
// At m=1, E0^(n+1) E1 A0 B0 (C1 D0 B0)^(n+3) C0 gives G(0,n+3).
// At m>=2, E0^(n+1) E1 and the suffix below give [E0] 0^a (10)^b 1^(m-2).
// n=2h:   (A1 D1)^(h+1) A1 D0 B0 C0       a=0, b=h+2, total 2n+8
// n=2h+1: (A1 D1)^(h+2) A0 B1 B1 B0 C0    a=3, b=h+1, total 2n+10
// A pass E0^(a+1) E1 A0 B1^(a+4) B0 C0 costs 2a+9, removes two pairs
// and adds 5 to a. With only one pair, a pass consumes that pair and
// one trailing 1, adding 4 to a. If there is no trailing 1, stop instead:
// the lone 10 is already the mark in G(a,1). See BBB5-proof.pdf, page 2.
#include <gmpxx.h>
#include <array>
#include <climits>
#include <iostream>
#include <map>
#include <stdexcept>
using Z = mpz_class;
static_assert(sizeof(long)*CHAR_BIT >= 64, "Use a 64-bit long");
void require(bool ok) { if (!ok) throw std::logic_error("check failed"); }

// Apply the tape words above, summing the arithmetic progression of pass costs.
Z round_cost(Z& n, long& m) {
    require(m > 0);
    if (m == 1) {
        require(n >= 0 && n < 1000000000L);  // only used for the prefix
        Z t = 4*n + 14;
        m = n.get_si() + 3;
        n = 0;
        return t;
    }
    const long odd = mpz_odd_p(n.get_mpz_t()) ? 1 : 0;
    const long a = 3*odd;
    const Z b = n/2 + 2-odd, q = b/2;
    const long r = mpz_odd_p(b.get_mpz_t()) ? 1 : 0;
    const long extra = m >= 3 ? r : 0;
    const Z p = q + extra;
    const Z t = 2*n+8+2*odd + p*(2*a+9+5*(p-1));
    n = a+5*q+4*extra;
    m = m >= 3 ? m-2-r : r;
    return t;
}

// For m>=3 the above simplifies to f(n)=5 floor(n/4)+C[n mod 4].
// Adding 4^k h to n leaves the next k choices unchanged and adds 5^k h
// to the result, by induction. Process the low part recursively, then
// put the high part back. Every recursive block runs to its full length.
Z walk(Z n, unsigned k, long& m) {
    static std::map<unsigned,Z> powers;
    if (!powers.count(k)) mpz_ui_pow_ui(powers[k].get_mpz_t(),5,k);
    const Z high = n >> (2*k);
    mpz_fdiv_r_2exp(n.get_mpz_t(),n.get_mpz_t(),2*k);
    if (k <= 20) {
        // At entry x < 4^20. Throughout x < 5^20 + 36*(5/4)^20 < 2^47.
        constexpr std::array<long,4> C{5,7,9,8}, D{2,3,3,2};
        long x = n.get_si();
        for (unsigned i=0; i<k; ++i) {
            require(m>=3);
            m -= D[x%4];
            x = 5*(x/4)+C[x%4];
        }
        n = x;
    } else {
        n = walk(n,k/2,m);
        n = walk(n,k-k/2,m);
    }
    return n + powers.at(k)*high;
}

int main() {
    Z n = 0, t = 6;
    long m = 1;
    for (int i=0; i<90; ++i) t += round_cost(n,m);
    require(n==0 && m==161662823 && t==14519370483392333L);
    std::cout << "last refill at step " << t << ", m = " << m << std::endl;
    n = walk(n,64665864,m);
    require(m==4 && n%4==3);
    Z last_two = round_cost(n,m);
    require(m==2 && n%4==3);
    last_two += round_cost(n,m);
    require(m==0);  // The round ended in C0. From here only E0 is possible.
    Z bound;
    mpz_ui_pow_ui(bound.get_mpz_t(),10,12533542);
    require(last_two > bound);
    std::cout << "last two rounds > 10^12533542 steps, last C0 then only E0 forever\n";
}
