// https://atcoder.jp/contests/abc400/tasks/abc400_e

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll
template<typename T>
using v=vector<T>;
using vi=v<int>;
#define pb push_back
#define all(v) v.begin(),v.end()

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int mx=1e6;
    vi cnt(mx+1,0);
    for (int i=2; i<=mx; ++i) {
        if (cnt[i]) continue;
        for (int j=i; j<=mx; j+=i) ++cnt[j];
    }
    vi p;
    for (int i=2; i<=mx; ++i) {
        if (cnt[i]==2) p.pb(i*i);
    }

    int t;
    cin >> t;
    while (t--) {
        int a;
        cin >> a;
        print(*prev(upper_bound(all(p),a)));
    }

    return 0;
}
