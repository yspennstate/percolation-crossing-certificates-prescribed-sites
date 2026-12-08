// Exact optimal and maximum-pivotal-policy costs over all ternary restrictions.
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <memory>
#include <vector>

using U = std::uint32_t;
struct Values {
    U wins, optimal, greedy_min, greedy_max;
};

int main(int argc, char** argv) {
    if (argc != 3) return 1;
    const int width=std::atoi(argv[1]), height=std::atoi(argv[2]);
    const int sites=width*height;
    if (width<=0 || height<=0 || sites>16) return 1;
    std::vector<U> power(sites+1,1), adjacency(sites);
    for (int i=0;i<sites;i++) power[i+1]=3*power[i];
    U left=0, right=0;
    const int dx[]={1,-1,0,0,1,-1}, dy[]={0,0,1,-1,-1,1};
    for (int i=0;i<sites;i++) {
        const int x=i%width, y=i/width;
        if (x==0) left|=1u<<i;
        if (x==width-1) right|=1u<<i;
        for (int k=0;k<6;k++) {
            const int xx=x+dx[k], yy=y+dy[k];
            if (xx>=0 && xx<width && yy>=0 && yy<height)
                adjacency[i]|=1u<<(yy*width+xx);
        }
    }
    auto crossing=[&](U open) {
        U seen=left&open, fresh=seen;
        while (fresh) {
            if (fresh&right) return true;
            U next=0;
            while (fresh) {
                const int bit=std::countr_zero(fresh);
                fresh&=fresh-1;
                next|=adjacency[bit];
            }
            fresh=next&open&~seen;
            seen|=fresh;
        }
        return false;
    };
    // Digit 0 closed, 1 open, 2 unknown. Every child has a smaller index.
    std::unique_ptr<Values[]> table(new Values[power[sites]]);
    std::array<int,16> digits{};
    std::array<U,16> free_power{};
    for (U state=0;state<power[sites];state++) {
        U open=0;
        int free=0;
        for (int i=0;i<sites;i++) {
            if (digits[i]==1) open|=1u<<i;
            if (digits[i]==2) free_power[free++]=power[i];
        }
        Values v{};
        if (free==0) v.wins=crossing(open);
        else {
            const U offset=free_power[0], mass=1u<<free;
            v.wins=table[state-offset].wins+table[state-2*offset].wins;
            if (v.wins && v.wins!=mass) {
                U best=std::numeric_limits<U>::max(), max_piv=0;
                U lo=best, hi=0;
                for (int j=0;j<free;j++) {
                    const U step=free_power[j];
                    const auto &one=table[state-step], &zero=table[state-2*step];
                    best=std::min(best,one.optimal+zero.optimal);
                    const U piv=one.wins-zero.wins;
                    if (piv>max_piv) {
                        max_piv=piv;
                        lo=std::numeric_limits<U>::max();
                        hi=0;
                    }
                    if (piv==max_piv) {
                        lo=std::min(lo,one.greedy_min+zero.greedy_min);
                        hi=std::max(hi,one.greedy_max+zero.greedy_max);
                    }
                }
                v.optimal=mass+best;
                v.greedy_min=mass+lo;
                v.greedy_max=mass+hi;
            }
        }
        table[state]=v;
        for (int i=0;i<sites;i++) {
            if (++digits[i]<3) break;
            digits[i]=0;
        }
    }
    const U root=power[sites]-1;
    const auto &v=table[root];
    std::cout<<"width height assignments wins optimal greedy_min greedy_max\n"
             <<width<<" "<<height<<" "<<(1u<<sites)<<" "<<v.wins<<" "
             <<v.optimal<<" "<<v.greedy_min<<" "<<v.greedy_max<<"\n";
    std::cout<<"first_site pivotal_assignments optimal_cost_total_if_first\n";
    for (int i=0;i<sites;i++) {
        const auto &one=table[root-power[i]], &zero=table[root-2*power[i]];
        std::cout<<i<<" "<<one.wins-zero.wins<<" "
                 <<(1u<<sites)+one.optimal+zero.optimal<<"\n";
    }
}
