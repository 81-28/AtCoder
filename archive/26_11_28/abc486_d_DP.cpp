// https://atcoder.jp/contests/abc486/tasks/abc486_d

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll
constexpr int INF=numeric_limits<int>::max()/4;
template<typename T>
using v=vector<T>;
using vi=v<int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
template<typename T>inline bool chmin(T& a,const T& b){if(a>b){a=b;return 1;}return 0;}

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n;
    cin >> n;
    // dp[i]:レベルiとなるための最小値
    vi dp(n+2,INF);
    dp[1]=0;
    int l,p;
    rep(i,n-1) {
        cin >> l >> p;
        for (int j=n+1; j>l; --j) {
            chmin(dp[j],dp[j-1]+p);
        }
    }
    cin >> l >> p;
    if (l>n || dp[l]==INF) print(-1);
    else print(dp[l]+p);

    return 0;
}
