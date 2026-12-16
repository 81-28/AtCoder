// https://atcoder.jp/contests/abc456/tasks/abc456_e

#include<bits/stdc++.h>
using namespace std;

template<typename T>
using v=vector<T>;
using vi=v<int>;
using vvi=v<vi>;
using pii=pair<int,int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define pb push_back

template<typename T>
istream &operator>>(istream &is,v<T> &v){for(T &in:v)is>>in;return is;}
#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}
#define YesNo(x) print(x?"Yes":"No")


void solve() {
    int n,m,w;
    cin >> n >> m;
    vvi g(n);
    rep(i,n) g[i].pb(i);
    v<string> s(n);
    while (m--) {
        int u,v;
        cin >> u >> v;
        --u,--v;
        g[u].pb(v);
        g[v].pb(u);
    }
    cin >> w >> s;

    // deg[i][j]:{都市i,曜日j}の入次数
    vvi deg(n,vi(w,0));
    queue<pii> q;
    int cnt=0;
    rep(i,n)rep(j,w) {
        if (s[i][j]=='x') continue;
        ++cnt;
        // 前日に移動元となれる都市を数える
        int k=(j+w-1)%w;
        for (int pre:g[i]) {
            if (s[pre][k]=='o') ++deg[i][j];
        }
        if (deg[i][j]==0) q.push({i,j});
    }

    // 入次数が0の状態を順に削除
    while (!q.empty()) {
        auto [i,j]=q.front();
        q.pop();
        --cnt;
        int k=(j+1)%w;
        for (int nxt:g[i]) {
            if (s[nxt][k]=='x') continue;
            if (--deg[nxt][k]==0) q.push({nxt,k});
        }
    }
    // 頂点が残っていれば閉路が存在する
    YesNo(cnt>0);
}

signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();

    return 0;
}
