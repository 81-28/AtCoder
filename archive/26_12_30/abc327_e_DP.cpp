// https://atcoder.jp/contests/abc327/tasks/abc327_e

#include<bits/stdc++.h>
using namespace std;

using ld=long double;
constexpr ld INF=numeric_limits<ld>::max()/4;
template<typename T>
using v=vector<T>;
using vi=v<int>;
#define rep1(i,n) for(int i=1;i<=(int)(n);++i)
#define rrep(i,n) for(int i=(int)(n-1);i>=0;--i)
#define rrep1(i,n) for(int i=(int)(n);i>0;--i)
template<typename T>inline bool chmax(T& a,const T& b){if(a<b){a=b;return 1;}return 0;}

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
    cout<<fixed<<setprecision(16);

    int n;
    cin >> n;
    vi p(n);
    rrep(i,n) cin >> p[i];
    v<ld> ni(n,1);
    rep1(i,n-1) ni[i]=ni[i-1]*0.9;
    // 逆から考える
    // dp[i][j]:最初のi個のうちj個を採用した場合の分子の最大値
    v dp(n+1,-INF);
    dp[0]=0;
    for (int q:p) {
        rrep1(j,n) chmax(dp[j],dp[j-1]+q*ni[j-1]);
    }
    ld ans=-INF,d=0;
    rep1(i,n) {
        d+=ni[i-1];
        chmax(ans,dp[i]/d - 1200/sqrtl(i));
    }
    print(ans);

    return 0;
}
