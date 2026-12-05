// https://atcoder.jp/contests/abc487/tasks/abc487_b

#include<bits/stdc++.h>
using namespace std;

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int a,b;
    cin >> a >> b;
    int d=2*a-b;
    if (d<=0) {
        print(-1);
        return 0;
    }
    int ans=1;
    while (d<a) {
        d*=2;
        ++ans;
    }
    print(ans);

    return 0;
}
