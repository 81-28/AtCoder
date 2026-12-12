// https://atcoder.jp/contests/abc488/tasks/abc488_a

#include<bits/stdc++.h>
using namespace std;

#define rep(i,n) for(int i=0;i<(int)(n);++i)

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}
#define YesNo(x) print(x?"Yes":"No")


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    string s,t,u;
    cin >> s >> t >> u;
    rep(i,2)rep(j,2) {
        if (s[i]!=u[0]) continue;
        if (t[j]!=u[1]) continue;
        YesNo(1);
        return 0;
    }
    YesNo(0);

    return 0;
}
