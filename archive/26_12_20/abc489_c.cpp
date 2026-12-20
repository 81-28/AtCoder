// https://atcoder.jp/contests/abc489/tasks/abc489_c

#include<bits/stdc++.h>
using namespace std;

template<typename T>
using v=vector<T>;
using vi=v<int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define all(v) v.begin(),v.end()

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,q;
    cin >> n >> q;
    vi l(n),r(n);
    rep(i,n) cin >> l[i] >> r[i];
    sort(all(l)),sort(all(r));
    while (q--) {
        int s,e;
        cin >> s >> e;
        auto i=upper_bound(all(r),s)-r.begin();
        auto j=l.end()-lower_bound(all(l),e);
        print(i+j);
    }

    return 0;
}
