// https://atcoder.jp/contests/arc116/tasks/arc116_a

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll
#define rep(i,n) for(int i=0;i<(int)(n);++i)

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


string s[]={
    "Odd",
    "Same",
    "Even"
};

void solve() {
    int n;
    cin >> n;
    int cnt=0;
    rep(i,2) {
        if (n&1) continue;
        n/=2,++cnt;
    }
    print(s[cnt]);
}

signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();

    return 0;
}
