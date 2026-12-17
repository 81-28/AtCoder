// https://atcoder.jp/contests/abc354/tasks/abc354_e

#include<bits/stdc++.h>
using namespace std;

template<typename T>
using v=vector<T>;
using vi=v<int>;
using vvi=v<vi>;
using vb=v<bool>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define rep1(i,n) for(int i=1;i<=(int)(n);++i)

template<typename T>
istream &operator>>(istream &is,v<T> &v){for(T &in:v)is>>in;return is;}
#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n;
    cin >> n;
    vvi a(n,vi(2));
    cin >> a;
    int m=1<<n;
    // 状態i:iのjビット目が立っていたら、そのカードが残っている状態
    // dp[i]:状態iで回ってきた時に勝てるかどうか
    vb dp(m,0);
    // 昇順に探索することで、それに遷移できる状態は既に計算済みである
    rep1(k,m-1) {
        // 1種類でも相手に負け確定を渡せるなら、勝ち
        bool win=0;
        rep(i,n) {
            if (!((k>>i)&1)) continue;
            for (int j=i+1; j<n; ++j) {
                if (!((k>>j)&1)) continue;
                if (a[i][0]!=a[j][0] && a[i][1]!=a[j][1]) continue;
                int prev=k^(1<<i)^(1<<j);
                if (!dp[prev]) {
                    win=1;
                    break;
                }
            }
            if (win) break;
        }
        dp[k]=win;
    }
    print(dp[m-1]?"Takahashi":"Aoki");

    return 0;
}
