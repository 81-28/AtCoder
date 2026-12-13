// https://atcoder.jp/contests/abc488/tasks/abc488_e

#include<bits/stdc++.h>
using namespace std;
#include<atcoder/all>
using namespace atcoder;

using ll=long long;
#define int ll
template<typename T>
using v=vector<T>;
using vi=v<int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define all(v) v.begin(),v.end()
#define uniq(v) v.erase(unique(v.begin(),v.end()),v.end()) // sort後に使用する

template<typename T>
istream &operator>>(istream &is,v<T> &v){for(T &in:v)is>>in;return is;}
#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


using S=int;
S op(const S& a,const S& b){return a+b;}
S e(){return {};}

signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,k;
    cin >> n >> k;
    vi a(n);
    cin >> a;

    // xをニブタン
    // (a[l]+...+a[r])/(r-l+1) < x
    // (a[l]-x)+...+(a[r]-x) < 0
    // s[r]-s[l-1] < 0
    // s[r] < s[l-1]
    // 累積和の転倒数

    // [l,r)
    int l=0,r=2e9;
    while (l+1<r) {
        int m=(l+r)/2;
        // 累積和
        vi s(n+1,0);
        rep(i,n) s[i+1]=s[i]+a[i]-m;
        // 座圧
        vi ss=s;
        sort(all(ss)),uniq(ss);
        int len=ss.size();
        // 転倒数
        segtree<S,op,e> t(len);
        int res=0;
        rep(i,n+1) {
            int j=lower_bound(all(ss),s[i])-ss.begin();
            res+=i-t.prod(0,j+1);
            t.set(j,t.get(j)+1);
        }
        if (res<k) l=m;
        else r=m;
    }
    print(l);

    return 0;
}
