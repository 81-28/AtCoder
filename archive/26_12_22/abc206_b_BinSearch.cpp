// https://atcoder.jp/contests/abc206/tasks/abc206_b

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n;
    cin >> n;
    // (l,r]
    int l=0,r=n;
    while (l+1<r) {
        int m=(l+r)/2;
        if (m*(m+1)/2<n) l=m;
        else r=m;
    }
    print(r);

    return 0;
}
