// https://paiza.jp/works/mondai/vantan_2021/vantan_2021__q4_knn

#include<bits/stdc++.h>
using namespace std;
#include<atcoder/segtree>
using namespace atcoder;

using ll=long long;
#define int ll
constexpr int INF=numeric_limits<int>::max()/4;
template<typename T>
using v=vector<T>;
using vi=v<int>;
using pii=pair<int,int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define pb push_back
#define all(v) v.begin(),v.end()
#define uniq(v) v.erase(unique(v.begin(),v.end()),v.end()) // sort後に使用する

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


// {そのクラスの個数,クラス}
struct S{
    int cnt,c;
    S(const int& x,const int& y) {cnt=x,c=y;}
    S(const int& x) {cnt=0,c=x;}
    S(){cnt=0,c=INF;}
};
S op(const S& a,const S& b){
    if (a.cnt==b.cnt) return a.c<b.c?a:b;
    return a.cnt>b.cnt?a:b;
}
S e(){return S();}

S add(const S& a,const int& x) {
    return {a.cnt+x,a.c};
}

signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n;
    cin >> n;
    v<tuple<int,int,int>> t(n);
    vi cc;
    for (auto&[x,y,c]:t) {
        cin >> x >> y >> c;
        cc.pb(c);
    }
    sort(all(cc)),uniq(cc);
    int l=cc.size();
    unordered_map<int,int> idx;
    rep(i,l) idx[cc[i]]=i;

    int xx,yy,q;
    cin >> xx >> yy >> q;
    // {距離^2,クラス}
    v<pii> p(n);
    rep(i,n) {
        auto[x,y,c]=t[i];
        auto&[d,j]=p[i];
        d=(x-xx)*(x-xx)+(y-yy)*(y-yy);
        j=idx[c];
    }
    sort(all(p));

    v<S> init(l);
    rep(i,l) init[i]=S(i);
    segtree<S,op,e> seg(init);
    vi ans(n);
    rep(i,n) {
        auto[d,c]=p[i];
        seg.set(c,add(seg.get(c),1));
        ans[i]=cc[seg.all_prod().c];
    }
    while (q--) {
        int k;
        cin >> k;
        print(ans[--k]);
    }

    return 0;
}