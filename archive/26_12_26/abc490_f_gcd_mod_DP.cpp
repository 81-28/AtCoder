// https://atcoder.jp/contests/abc490/tasks/abc490_f

#include<bits/stdc++.h>
using namespace std;

constexpr int INF=numeric_limits<int>::max()/2;
template<typename T>
using v=vector<T>;
using vi=v<int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
template<typename T>inline bool chmin(T& a,const T& b){if(a>b){a=b;return 1;}return 0;}

template<typename T>
istream &operator>>(istream &is,v<T> &v){for(T &in:v)is>>in;return is;}
#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,k;
    cin >> n >> k;
    vi a(n),b(n);
    cin >> a >> b;
    vi d(n);
    rep(i,n) d[i]=(b[i]-a[i]+8)%8;

    // dp[i]:末尾のライトの変化量がiとなる最小回数
    vi dp(8,INF);
    dp[0]=0;
    // kだけ移動するので、g個の連結成分となる
    int g=gcd(n,k);
    // 始点
    rep(i,g) {
        vi ndp(8,INF);
        // 始点の操作回数
        rep(j,8) {
            // 現在地,xと比較した操作回数
            int x=i,y=j;
            int res=0,sm=0;
            do {
                res+=y;
                // 末尾に影響する
                if (x<k) sm=(sm+y)%8;
                x=(x+k)%n;
                // k個先の操作回数
                y=(y+d[x]-d[(x+n-1)%n]+8)%8;
            } while (x!=i);
            // 矛盾
            if (y!=j) continue;

            rep(l,8) {
                if (dp[l]==INF) continue;
                chmin(ndp[(l+sm)%8],dp[l]+res);
            }
        }
        swap(dp,ndp);
    }
    int ans=dp[d[k-1]];
    print(ans==INF?-1:ans);

    return 0;
}
