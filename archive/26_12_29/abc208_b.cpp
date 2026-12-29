// https://atcoder.jp/contests/abc208/tasks/abc208_b

#include<bits/stdc++.h>
using namespace std;

template<typename T>
using v=vector<T>;
using vi=v<int>;
#define rep1(i,n) for(int i=1;i<=(int)(n);++i)

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    vi f(11,1);
    rep1(i,10) f[i]=f[i-1]*i;
    int p;
    cin >> p;
    int ans=0;
    for (int i=10; i; --i) {
        int r=p/f[i];
        int d=min(r,100);
        p-=d*f[i];
        ans+=d;
    }
    print(ans);

    return 0;
}
