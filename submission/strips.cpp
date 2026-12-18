#include <array>
#include <vector>
#include <cassert>
#include <unordered_map>
#include <iostream>
#include <algorithm>
using namespace std;
#ifdef NDEBUG
#error "Keep assertions enabled"
#endif
struct Word {
    int partner[14]{}, leg[14]{}, p=0;
};

// Classify by the first endpoint: free, or enclosing a perfect submatching.
vector<Word> list(int n,bool closed=false) {
    if (n==0) return {Word{}};
    vector<Word> out;
    for (int j=closed?1:0;j<n;j+=(j==0?1:2)) {
        auto tail=list(n-j-1,closed);
        for (auto &x:list(j?j-1:0,true)) for (auto &y:tail) {
            Word z;
            if (j==0) {
                z.partner[0]=-1;
                z.leg[z.p++]=0;
            } else {
                z.partner[0]=j;
                z.partner[j]=0;
                for (int i=1;i<j;i++) z.partner[i]=x.partner[i-1]+1;
            }
            for (int i=j+1;i<n;i++) {
                int h=y.partner[i-j-1];
                z.partner[i]=h<0?-1:h+j+1;
                if (h<0) z.leg[z.p++]=i;
            }
            out.push_back(z);
        }
    }
    return out;
}


// Keep slots not covered by any cap; trace from a free end back to this rim.
unsigned exposed(const Word& a,const Word& b) {
    unsigned mask=1;
    for (int t=0;t<a.p;) {
        int x=a.leg[t];
        while (b.partner[x]>=0) {
            x=b.partner[x];
            if (a.partner[x]<0) {
                assert(x>a.leg[t]);
                while (a.leg[t]!=x) ++t;
                break;
            }
            x=a.partner[x];
        }
        mask|=1u<<++t;
    }
    return mask;
}

// Consecutive exposed slots straddle a through end.
// Nonconsecutive exposed slots bracket a cap and have the same label.
vector<int> labels(unsigned mask) {
    vector<int> s;
    int h=0;
    for (int i=0;mask>>i;i++) {
        if (i && (mask>>(i-1)&3u)==3u) h++;
        s.push_back((mask>>i&1u)?h:-1);
    }
    return s;
}
void table(int r) {
    int n=r+1;
    auto words=list(r);
    unordered_map<unsigned,int> freq;
    for (auto &u:words) for (auto &v:words) ++freq[exposed(u,v)*65536u+exposed(v,u)];
    vector<array<long long,3>> counts(n*n*n*n);
    for (auto [tag,m]:freq) {
        auto u=labels(tag>>16),v=labels(tag&65535u);
        assert(u.back()==v.back());
        int p=int(u.size())-1,q=int(v.size())-1;
        for (int x=0;x<=p;x++) for (int y=0;y<=q;y++) {
            unsigned top=0;
            for (int i=x;i<=p;i++) {
                if (u[i]>=0) top|=1u<<u[i];
                unsigned bot=0;
                for (int j=q-y;j>=0;j--) {
                    if (v[j]>=0) bot|=1u<<v[j];
                    auto &a=counts[((x*n+j)*n+p-i)*n+y];
                    unsigned hit=top&bot;
                    if (hit&0x5555u) a[0]+=m;
                    if (hit&0xaaaau) a[1]+=m;
                    if (hit) a[2]+=m;
                }
            }
        }
    }
    for (auto z:counts) cout<<z[0]<<" "<<z[1]<<" "<<z[2]<<"\n";
}
int main() {
    for (int r=1;r<=14;r++) if (r%2 || r==14) table(r);
}
