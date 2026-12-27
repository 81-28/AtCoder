// https://atcoder.jp/contests/abc312/tasks/abc312_d

#include<bits/stdc++.h>
using namespace std;
#include<atcoder/all>
using namespace atcoder;

template<typename T>
using v=vector<T>;
using mint=modint998244353;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define all(v) v.begin(),v.end()

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    string s;
    cin >> s;
    int n=s.size()/2;
    // dp[i]:深さiであるパターン数
    v<mint> dp(n+1,0),ndp=dp;
    dp[0]=1;
    for (char c:s) {
        fill(all(ndp),0);
        if(c!=')') rep(j,n) ndp[j+1]=dp[j];
        if(c!='(') rep(j,n) ndp[j]+=dp[j+1];
        dp.swap(ndp);
    }
    print(dp[0].val());

    return 0;
}
