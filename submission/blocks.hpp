// Each block has two matching patterns with p and q free ends.
// States (x,j) and (p-i,y) are indexed in that order.
#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

#ifdef NDEBUG
#error "Keep assertions enabled"
#endif

constexpr int B = 14;
using Count = std::int64_t;
using Row = std::array<Count,3>;
using Table = std::vector<Row>;

struct Pattern {
    int slot[B+1]{}, p=0, from[B+1]{}, to[B+1]{}, pairs=0;
};

std::vector<Pattern> patterns(int r) {
    std::vector<Pattern> list;
    for (int mask=0; mask<(1<<r); ++mask) {
        Pattern z;
        bool ok=true;
        for (int i=0; i<r; ++i) {
            if ((mask>>i)&1) z.slot[++z.p]=i+1;
            else if (!z.p) { ok=false; break; }
            else {
                z.from[z.pairs]=z.slot[z.p--]-1;
                z.to[z.pairs++]=i+1;
            }
        }
        if (ok) list.push_back(z);
    }
    int sum=0;
    for (auto &z:list) sum+=z.p+1;
    assert(sum==(1<<r));
    return list;
}

int root(int *u,int i) {
    while (u[i]!=i) i=u[i];
    return i;
}
void join(int *u,const Pattern& z) {
    for (int i=0; i<z.pairs; ++i)
        u[root(u,z.from[i])]=root(u,z.to[i]);
}

Table build(int r) {
    assert(1<=r && r<=B);
    const int n=r+1;
    auto list=patterns(r);
    Table ans(n*n*n*n);
    for (auto &a:list) {
        int base[B+1];
        for (int i=0;i<n;i++) base[i]=i;
        join(base,a);
        for (auto &b:list) {
            int u[B+1];
            std::copy_n(base,n,u);
            join(u,b);
            int p=a.p,q=b.p,top[B+1],far[B+1];
            for (int t=0;t<=p;t++) top[t]=root(u,a.slot[t]);
            std::fill_n(far,n,-1);

            for (int j=q;j>=0;j--) {
                // Earliest slot >=j on each lower face.
                far[root(u,b.slot[j])]=q-j;
                for (int i=0;i<=p;i++) {
                    int h[3]={-1,-1,-1};
                    for (int x=i;x>=0;x--) {
                        h[x%2]=std::max(h[x%2],far[top[x]]);
                        h[2]=std::max(h[0],h[1]);
                        int offset=((x*n+j)*n+p-i)*n;
                        for (int c=0;c<3;c++) if (h[c]>=0) {
                            ans[offset][c]++;
                            if (h[c]<r) ans[offset+h[c]+1][c]--;
                        }
                    }
                }
            }
        }
    }
    for (int i=0;i<n*n*n*n;i++) {
        if (i%n) for (int c=0;c<3;c++) ans[i][c]+=ans[i-1][c];
        auto [g,o,t]=ans[i];
        assert(g>=0 && o>=0 && g<=t && o<=t && t<=g+o && t<=(1LL<<(2*r)));
    }
    return ans;
}
