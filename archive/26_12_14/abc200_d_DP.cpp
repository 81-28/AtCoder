// https://atcoder.jp/contests/abc200/tasks/abc200_d

#include<bits/stdc++.h>
using namespace std;

template<typename T>
using v=vector<T>;
using vi=v<int>;
using vvi=v<vi>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define pb push_back

template<typename T>
istream &operator>>(istream &is,v<T> &v){for(T &in:v)is>>in;return is;}
template<typename T>
ostream &operator<<(ostream &os,const v<T> &v){for(int i=0;i<(int)v.size();++i)os<<(i?" ":"")<<v[i];return os;}
#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}
#define YesNo(x) print(x?"Yes":"No")


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,m=200;
    cin >> n;
    vi a(n);
    cin >> a;
    // dp[j]: 余りがjとなる空でない部分集合の添字
    vvi dp(m);

    // 部分集合を登録し、衝突したら答えを出力する
    auto add=[&](int r,const vi& b){
        if (dp[r].empty()) {
            dp[r]=b;
            return 0;
        }
        YesNo(1);
        for (const vi&p:{dp[r],b}) print(p.size(),p);
        return 1;
    };

    rep(i,n) {
        vvi prev=dp;
        int r=a[i]%m;
        // a[i]だけを選ぶ
        if (add(r,{i+1})) return 0;
        // 既存の部分集合にa[i]を追加する
        rep(j,m) {
            if (prev[j].empty()) continue;
            vi b=prev[j];
            b.pb(i+1);
            if (add((j+r)%m,b)) return 0;
        }
    }
    YesNo(0);

    return 0;
}
