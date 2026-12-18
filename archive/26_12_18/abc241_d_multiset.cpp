// https://atcoder.jp/contests/abc241/tasks/abc241_d

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll
constexpr int INF=numeric_limits<int>::max()/4;
#define rep(i,n) for(int i=0;i<(int)(n);++i)

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int q;
    cin >> q;
    multiset<int> s;
    rep(i,5) {
        s.insert(-1);
        s.insert(INF);
    }
    while (q--) {
        int m,x,k;
        cin >> m >> x;
        if (m==1) s.insert(x);
        if (m==2) {
            cin >> k;
            auto it=s.upper_bound(x);
            rep(i,k) --it;
            print(*it);
        }
        if (m==3) {
            cin >> k;
            auto it=s.lower_bound(x);
            rep(i,k-1) ++it;
            print(*it==INF?-1:*it);
        }
    }

    return 0;
}
