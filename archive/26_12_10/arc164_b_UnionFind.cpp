// https://atcoder.jp/contests/arc164/tasks/arc164_b

#include<bits/stdc++.h>
using namespace std;

template<typename T>
using v=vector<T>;
using vi=v<int>;
using pii=pair<int,int>;

template<typename T>
istream &operator>>(istream &is,v<T> &v){for(T &in:v)is>>in;return is;}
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

    // 同じ成分か
    bool same(const int& u,const int& v) {
        return root(u)==root(v);
    }
};


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,m;
    cin >> n >> m;
    v<pii> p(m);
    for (auto&[a,b]:p) {
        cin >> a >> b;
        --a,--b;
    }
    vi c(n);
    cin >> c;
    UnionFind uf(n);
    for (auto[a,b]:p) {
        if (c[a]!=c[b]) uf.unite(a,b);
    }
    for (auto[a,b]:p) {
        if (c[a]!=c[b] || !uf.same(a,b)) continue;
        YesNo(1);
        return 0;
    }
    YesNo(0);

    return 0;
}
