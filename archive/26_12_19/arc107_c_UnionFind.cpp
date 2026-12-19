// https://atcoder.jp/contests/arc107/tasks/arc107_c

#include<bits/stdc++.h>
using namespace std;
#include<atcoder/all>
using namespace atcoder;

template<typename T>
using v=vector<T>;
using vi=v<int>;
using vvi=v<vi>;
using mint=modint998244353;
#define rep(i,n) for(int i=0;i<(int)(n);++i)

template<typename T>
istream &operator>>(istream &is,v<T> &v){for(T &in:v)is>>in;return is;}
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

    int n,k;
    cin >> n >> k;
    vvi a(n,vi(n));
    cin >> a;
    v<mint> fact(n+1,1);
    rep(i,n) fact[i+1]=fact[i]*(i+1);
    v uf(2,UnionFind(n));
    rep(i,n) {
        for (int j=i+1; j<n; ++j) {
            bool ok=1;
            rep(l,n) {
                if (a[i][l]+a[j][l]<=k) continue;
                ok=0;
                break;
            }
            if (ok) uf[0].unite(i,j);
            ok=1;
            rep(l,n) {
                if (a[l][i]+a[l][j]<=k) continue;
                ok=0;
                break;
            }
            if (ok) uf[1].unite(i,j);
        }
    }
    mint ans=1;
    rep(i,2) {
        vvi g=uf[i].groups();
        for (vi&vec:g) ans*=fact[vec.size()];
    }
    print(ans.val());

    return 0;
}
