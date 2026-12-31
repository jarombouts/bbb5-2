#pragma once
#include <array>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <algorithm>
#include <omp.h>
#include <string>
#include <vector>
using namespace std;
using u=uint64_t;
struct Op {int st,d,w;};
struct TM{
    Op a[10];
    TM(u k){for(auto &e:a){e={int(k>>2&7)*2,int(k&2)-1,int(k&1)};k>>=5;}}
    string name()const{
        string s;
        for(int i=0;i<10;++i){
            if(i&&i%2==0)s+='_';
            s+=char('0'+a[i].w);
            s+=a[i].d<0?'L':'R';
            s+=char('A'+a[i].st/2);
        }
        return s;
    }
};
