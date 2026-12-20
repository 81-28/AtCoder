// https://atcoder.jp/contests/abc489/tasks/abc489_d

#include<bits/stdc++.h>
using namespace std;

template<typename T>
using v=vector<T>;
using vi=v<int>;
using vvi=v<vi>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define pb push_back

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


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

    // 各連結成分に属する頂点を列挙
    vector<vector<int>> groups(int start=0) {
        vector<vector<int>> g(par.size());
        for(int i=start;i<(int)par.size();++i) {
            g[root(i)].push_back(i);
        }
        vector<vector<int>> res;
        for(auto& v:g) {
            if(!v.empty()) res.push_back(move(v));
        }
        return res;
    }
};


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n;
    cin >> n;
    // 枝分かれしない
    // 有向グラフで輪ができたらok
    vi a(n);
    UnionFind uf(n);
    vi b;
    rep(i,n) {
        cin >> a[i];
        --a[i];
        if (uf.unite(i,a[i])) b.pb(i);
    }
    UnionFind u(n);
    for (int i:b) {
        int j=i;
        do {
            u.unite(j,a[j]);
            j=a[j];
        } while (j!=i);
    }
    int ans=0;
    vvi g=u.groups();
    for (vi vec:g) {
        if (vec.size()<2) continue;
        ans+=vec.size();
    }
    print(ans);

    return 0;
}
