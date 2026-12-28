// https://atcoder.jp/contests/abc489/tasks/abc489_d

#include<bits/stdc++.h>
using namespace std;

template<typename T>
using v=vector<T>;
using vi=v<int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n;
    cin >> n;
    // 枝分かれしない
    // 有向グラフで輪ができたらok
    vi a(n),cnt(n);
    rep(i,n) {
        cin >> a[i];
        --a[i];
        ++cnt[a[i]];
    }
    queue<int> q;
    rep(i,n) {
        if (!cnt[i]) q.push(i);
    }
    int ans=n;
    while (!q.empty()) {
        int i=q.front();
        q.pop();
        --ans;
        if (!--cnt[a[i]]) q.push(a[i]);
    }
    print(ans);

    return 0;
}
