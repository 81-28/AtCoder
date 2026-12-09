// https://atcoder.jp/contests/abc270/tasks/abc270_e

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll
template<typename T>
using v=vector<T>;
using vi=v<int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define all(v) v.begin(),v.end()

template<typename T>
istream &operator>>(istream &is,v<T> &v){for(T &in:v)is>>in;return is;}
template<typename T>
ostream &operator<<(ostream &os,const v<T> &v){for(int i=0;i<(int)v.size();++i)os<<(i?" ":"")<<v[i];return os;}
#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,k;
    cin >> n >> k;
    vi a(n);
    cin >> a;
    vi b=a;
    sort(all(b));
    vi sm(n+1,0);
    rep(i,n) sm[i+1]=sm[i]+b[i];
    // それぞれのかごからl個(それ未満なら全て)のリンゴを食べることを考える
    // 合計がk以下となる最大の個数l
    // [l,r)
    int l=0,r=b.back()+1;
    while (l+1<r) {
        int m=(l+r)/2;
        auto it=upper_bound(all(b),m);
        int i=it-b.begin();
        int cnt=sm[i]+m*(n-i);
        if (cnt>k) r=m;
        else l=m;
    }
    for (int& val:a) {
        int mi=min(l,val);
        val-=mi,k-=mi;
    }
    for (int& val:a) {
        if (!k) break;
        if (!val) continue;
        --val,--k;
    }
    print(a);

    return 0;
}
