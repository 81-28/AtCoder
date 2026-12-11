// https://atcoder.jp/contests/abc451/tasks/abc451_e

#include<bits/stdc++.h>
using namespace std;

constexpr int INF=numeric_limits<int>::max()/4;
template<typename T>
using v=vector<T>;
using vi=v<int>;
using vvi=v<vi>;
using pii=pair<int,int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define pb push_back
#define all(v) v.begin(),v.end()
template<typename T>inline bool chmin(T& a,const T& b){if(a>b){a=b;return 1;}return 0;}

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}
#define YesNo(x) print(x?"Yes":"No")


class UnionFind {
public:
    // par[x]: 根なら -成分サイズ、根以外なら親
    vector<int> par;

    // n頂点のUnion-Find
    UnionFind(const int& n) {
        par=vector<int>(n,-1);
    }

    // 頂点xの根を返す（経路圧縮）
    int root(const int& x) {
        if(par[x]<0) return x;
        return par[x]=root(par[x]);
    }

    // 頂点uとvを統合（サイズが大きい方を根にする）
    // 返り値はsameと同じで、既に同じ成分ならtrue
    bool unite(const int& u,const int& v) {
        int a=root(u),b=root(v);
        if(a==b) return 1;
        if(par[a]>par[b]) swap(a,b);
        par[a]+=par[b];
        par[b]=a;
        return 0;
    }
};


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n;
    cin >> n;
    v<tuple<int,int,int>> t;
    vvi a(n,vi(n,0));
    rep(i,n-1)for(int j=i+1; j<n; ++j) {
        cin >> a[i][j];
        a[j][i]=a[i][j];
        t.pb({a[i][j],i,j});
    }
    sort(all(t));
    UnionFind uf(n);
    v<v<pii>> g(n);
    for (auto[a,i,j]:t) {
        if (uf.unite(i,j)) continue;
        g[i].pb({j,a});
        g[j].pb({i,a});
    }
    rep(i,n) {
        vi d(n,INF);
        queue<int> q;
        d[i]=0;
        q.push(i);
        while (!q.empty()) {
            int pos=q.front();
            q.pop();
            for (auto[nxt,dist]:g[pos]) {
                if (chmin(d[nxt],d[pos]+dist)) q.push(nxt);
            }
        }
        rep(j,n) {
            if (d[j]==a[i][j]) continue;
            YesNo(0);
            return 0;
        }
    }
    YesNo(1);

    return 0;
}
