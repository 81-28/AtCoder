// https://atcoder.jp/contests/arc167/tasks/arc167_a

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll
template<typename T>
using v=vector<T>;
using vi=v<int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define rall(v) v.rbegin(),v.rend()

template<typename T>
istream &operator>>(istream &is,v<T> &v){for(T &in:v)is>>in;return is;}
#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,m;
    cin >> n >> m;
    vi a(n);
    cin >> a;
    sort(rall(a));
    vi b(m,0);
    rep(i,n) {
        int j=i;
        if (j>=m) j=m-1-(j-m);
        b[j]+=a[i];
    }
    int ans=0;
    rep(i,m) ans+=b[i]*b[i];
    print(ans);

    return 0;
}
