// https://atcoder.jp/contests/abc407/tasks/abc407_e

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll
#define rep(i,n) for(int i=0;i<(int)(n);++i)

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


void solve() {
    int n,a;
    cin >> n >> a;
    // i=0は採用,残りは2つごとに見て、現在の最大を1つ採用
    int ans=a;
    priority_queue<int> q;
    rep(i,n-1) {
        rep(j,2) {
            cin >> a;
            q.push(a);
        }
        ans+=q.top();
        q.pop();
    }
    cin >> a;
    print(ans);
}

signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();

    return 0;
}
