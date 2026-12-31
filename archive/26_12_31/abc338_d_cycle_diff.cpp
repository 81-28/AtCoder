// https://atcoder.jp/contests/abc338/tasks/abc338_d

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll
template<typename T>
using v=vector<T>;
using vi=v<int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,m;
    cin >> n >> m;
    vi x(m);
    for (int&y:x) {
        cin >> y;
        --y;
    }
    // sm[i]:橋iを封鎖した時のスコア
    vi sm(n+1,0);
    rep(i,m-1) {
        auto[a,b]=minmax(x[i],x[i+1]);
        int d=b-a;
        sm[0]+=d;
        sm[a]+=n-2*d;
        sm[b]-=n-2*d;
    }
    rep(i,n) sm[i+1]+=sm[i];
    print(*min_element(sm.begin(),sm.end()-1));

    return 0;
}
