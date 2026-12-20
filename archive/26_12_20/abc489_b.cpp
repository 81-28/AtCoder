// https://atcoder.jp/contests/abc489/tasks/abc489_b

#include<bits/stdc++.h>
using namespace std;

using pii=pair<int,int>;

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,m;
    cin >> n >> m;
    set<pii> s;
    while (m--) {
        int a,b;
        cin >> a >> b;
        if (a>b) swap(a,b);
        s.insert({a,b});
    }
    print(s.size());

    return 0;
}
