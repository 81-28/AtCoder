// https://atcoder.jp/contests/abc256/tasks/abc256_e

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll
constexpr int INF=numeric_limits<int>::max()/4;
template<typename T>
using v=vector<T>;
using vi=v<int>;
using vvi=v<vi>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define pb push_back
template<typename T>inline bool chmin(T& a,const T& b){if(a>b){a=b;return 1;}return 0;}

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

    // 閉路があったら、閉路を崩すために1つは不満になるしかない
    // 閉路が2つ重なる場合があるかと思ったけど、枝分かれしないので、大丈夫
    int n;
    cin >> n;
    vi x(n),c(n);
    cin >> x >> c;
    v uf(2,UnionFind(n));
    vi a;
    rep(i,n) {
        if (uf[0].unite(i,--x[i])) a.pb(i);
    }
    for (int i:a) {
        int j=i;
        do {
            uf[1].unite(j,x[j]);
            j=x[j];
        } while (j!=i);
    }
    int ans=0;
    vvi g=uf[1].groups();
    for (vi vec:g) {
        if (vec.size()<2) continue;
        int mi=INF;
        for (int i:vec) chmin(mi,c[i]);
        ans+=mi;
    }
    print(ans);

    return 0;
}
