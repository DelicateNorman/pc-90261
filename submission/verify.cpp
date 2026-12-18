#include "blocks.hpp"
#include <iomanip>
#include <string>

constexpr int K=400, M=2663, W=K+B+1;
constexpr Count D=1LL<<59;
using Grid=std::vector<Count>;
using Series=std::array<Count,M+1>;

void free_step(const Grid& a,Grid& z) {
    for (int i=0;i<W;i++) {
        const int l=std::max(i-1,0)*W, h=(i+1)*W;
        for (int j=0;j<W;j++) {
            int b=std::max(j-1,0), d=j+1;
            Count x=a[l+b];
            if (d<W) x+=a[l+d];
            if (i+1<W) x+=a[h+b];
            if (i+1<W && d<W) x+=a[h+d];
            z[i*W+j]=x/4;
        }
    }
}

void exclude(const Grid& start,Grid& final,const Table& a,int r,int c) {
    const int n=r+1;
    for (int i=0;i<n;i++) for (int j=0;j<n;j++) {
        __int128 t=0;
        for (int x=0;x<n;x++) for (int y=0;y<n;y++)
            t+=__int128(start[x*W+y])*a[((x*n+y)*n+i)*n+j][c];
        // Round the removed mass up to the next integer unit.
        Count term=Count((t+((1LL<<(2*r))-1))>>(2*r));
        auto &v=final[i*W+j];
        v=std::max<Count>(0,v-term);
    }
}


Series avoid(int c,const std::array<Table,B+1>& a) {
    Grid v(W*W),z(W*W);
    Series ans{};
    for (int j=0;j<=K;j++) v[j]=D;
    for (int t=0;t<M;t+=B) {
        Grid start=v;
        for (int r=1;r<=B && t+r<=M;r++) {
            free_step(v,z);
            v.swap(z);
            if (r%2) {
                Grid last=v;
                exclude(start,last,a[r],r,c);
                __int128 sum=0;
                for (int i=0;i<=K;i++) sum+=last[i*W];
                assert(sum>=0 && sum<=D);
                ans[t+r]=Count(sum);
            }
            if (r==B) {
                exclude(start,v,a[r],r,c);
                for (int i=0;i<W;i++) for (int j=0;j<W;j++)
                    if (i>K || j>K) v[i*W+j]=0;
            }
        }
    }
    return ans;
}


// One avoidance probability differs by less than 1e-9;
// see deterministic estimates in the proof.
constexpr Count err=D/1000000000+1;
int main(int argc,char**argv) {
    Grid flat(W*W,D),test(W*W);
    free_step(flat,test);
    for (int i=0;i<W-1;i++) for(int j=0;j<W-1;j++) assert(test[i*W+j]==D);
    bool dump=argc==2 && std::string(argv[1])=="--tables";
    assert(argc==1 || dump);
    std::array<Table,B+1> a;
    for (int r=1;r<=B;r++) if ((r%2) || r==B) {
        a[r]=build(r);
        if (dump) for (auto z:a[r])
            std::cout<<z[0]<<" "<<z[1]<<" "<<z[2]<<"\n";
    }
    if (dump) return 0;
    auto g=avoid(0,a),o=avoid(1,a),u=avoid(2,a);
    Count smallest=D;
    int at=0;
    for (int m=1;m<=M;m+=2) {
        Count t=D-g[m]-o[m]+u[m], lo=t-2*err,hi=t+err;
        if (m<B) {
            constexpr Count both[]={1,14,208,3158,48520,751112,11688448};
            assert(g[m]==D/2 && o[m]==D/2);
            assert(t==D/2-both[m/2]*(D>>(2*m)));
        }
        if (m==1) assert(t==D/4);
        else if (m<M) {
            assert(__int128(lo)*1000000>__int128(D)*250037);
            if (lo<smallest) {smallest=lo;at=(m+1)/2;}
        } else {
            assert(hi<D/4);
            std::cout<<"n=1332 witness upper numerator: "<<hi<<"\n";
        }
    }
    std::cout<<"Scale: "<<D<<"; smallest lower numerator for n=2..1331: "
             <<smallest<<" at n="<<at<<"\n";
    std::cout<<"n=1 equality; 2..1331 strictly above 250037/1000000.\n";
}
