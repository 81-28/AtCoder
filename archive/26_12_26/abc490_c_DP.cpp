// https://atcoder.jp/contests/abc490/tasks/abc490_c

#include<bits/stdc++.h>
using namespace std;

constexpr int INF=numeric_limits<int>::max()/4;
template<typename T>
using v=vector<T>;
using vi=v<int>;
using vvi=v<vi>;

#define rep(i,n) for(int i=0;i<(int)(n);++i)
template<typename T>inline bool chmax(T& a,const T& b){if(a<b){a=b;return 1;}return 0;}

template<typename T>
istream &operator>>(istream &is,v<T> &v){for(T &in:v)is>>in;return is;}
#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}

template<typename T>
T max(const v<T>& v){return *max_element(v.begin(),v.end());}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int w;
    v<string> s(2);
    cin >> w >> s;
    // dp[i][j]:位置iで状態jの時の最大数
    vvi dp(w+1,vi(3,-INF));
    dp[0][0]=0;
    rep(i,w) {
        chmax(dp[i+1][0],max(dp[i]));
        if (s[0][i]=='.') chmax(dp[i+1][1],max(dp[i][0],dp[i][2])+1);
        if (s[1][i]=='.') chmax(dp[i+1][2],max(dp[i][0],dp[i][1])+1);
    }
    print(max(dp[w]));

    return 0;
}
