// https://atcoder.jp/contests/abc489/tasks/abc489_e

#include<bits/stdc++.h>
using namespace std;
#include<atcoder/all>
using namespace atcoder;

using ll=long long;
#define int ll
template<typename T>
using v=vector<T>;
using vi=v<int>;
using vvi=v<vi>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define pb push_back

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


using S=int;
S op(const S& a,const S& b){return a+b;}
S e(){return {};}

signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,m;
    cin >> n >> m;
    // a[s]=s+l として、
    // s+l+1以前に、m+s-1以上がいくつあるかを数える

    // a[s]:始点がsである区間の終点
    // b[r]:終点がrである区間の始点
    vvi a(m*2),b(m*2);
    rep(i,n) {
        int s,l;
        cin >> s >> l;
        --s;
        int r=s+l;
        a[s].pb(r);
        a[s+m].pb(r+m);
        b[r].pb(s);
    }
    segtree<S,op,e> t(m*3);
    int ans=0;
    rep(i,m*2) {
        for (int r:a[i]) t.set(r,t.get(r)+1);
        for (int s:b[i]) ans+=t.prod(s+m,m*3);
    }
    print(ans/2);

    return 0;
}
