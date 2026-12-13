// https://atcoder.jp/contests/abc488/tasks/abc488_d

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll
template<typename T>
using v=vector<T>;
using vi=v<int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,m=18;
    cin >> n;
    // p[i][j]:2^i回の操作でjから移動する位置
    vi p(n);
    for (int&a:p) {
        cin >> a;
        --a;
    }
    rep(i,m) {
        vi pp(n);
        rep(j,n) pp[j]=p[p[j]];
        p=move(pp);
    }
    // 一度一緒になったら、離れることはない
    // 沢山の操作の後、一緒の場所にいる人のペアを数える
    vi cnt(n,0);
    rep(i,n) ++cnt[p[i]];
    int ans=0;
    rep(i,n) ans+=cnt[i]*(cnt[i]-1)/2;
    print(ans);

    return 0;
}
