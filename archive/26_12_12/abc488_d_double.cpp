// https://atcoder.jp/contests/abc488/tasks/abc488_d

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll
template<typename T>
using v=vector<T>;
using vi=v<int>;
using vvi=v<vi>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)

template<typename T>
istream &operator>>(istream &is,v<T> &v){for(T &in:v)is>>in;return is;}
#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,m=18;
    cin >> n;
    // p[i][j]:2^i回の操作でjから移動する位置
    vvi p(m+1,vi(n));
    for (int&a:p[0]) {
        cin >> a;
        --a;
    }
    rep(i,m)rep(j,n) p[i+1][j]=p[i][p[i][j]];
    // 一度一緒になったら、離れることはない
    // 沢山の操作の後、一緒の場所にいる人のペアを数える
    vi cnt(n);
    rep(i,n) ++cnt[p[m][i]];
    int ans=0;
    rep(i,n) ans+=cnt[i]*(cnt[i]-1)/2;
    print(ans);

    return 0;
}
