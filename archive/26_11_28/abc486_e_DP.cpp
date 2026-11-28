// https://atcoder.jp/contests/abc486/tasks/abc486_e

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll
template<typename T>
using v=vector<T>;
using vi=v<int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define all(v) v.begin(),v.end()
template<typename T>inline bool chmax(T& a,const T& b){if(a<b){a=b;return 1;}return 0;}

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}

template<typename T>
T max(const v<T>& v){return *max_element(v.begin(),v.end());}


void solve() {
    int n,m;
    cin >> n >> m;
    v<array<int,3>> t(m);
    for (auto&[c,u,v]:t) {
        cin >> u >> v >> c;
        --u,--v;
    }
    sort(all(t));
    // dp[i]:頂点iで終わる時の最大値
    vi dp(n,0),ndp(n,0);
    rep(l,m) {
        int r=l+1;
        while (r<m && t[l][0]==t[r][0]) ++r;
        for (int i=l;i<r;++i) {
            auto[c,u,v]=t[i];
            chmax(ndp[v],dp[u]+c);
            chmax(ndp[u],dp[v]+c);
        }
        for (int i=l;i<r;++i) {
            auto[c,u,v]=t[i];
            chmax(dp[u],ndp[u]);
            chmax(dp[v],ndp[v]);
        }
        l=r-1;
    }
    print(max(dp));
}

signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();

    return 0;
}
