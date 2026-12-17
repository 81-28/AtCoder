// https://atcoder.jp/contests/arc170/tasks/arc170_b

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll
template<typename T>
using v=vector<T>;
using vi=v<int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define rep1(i,n) for(int i=1;i<=(int)(n);++i)
template<typename T>inline bool chmax(T& a,const T& b){if(a<b){a=b;return 1;}return 0;}

template<typename T>
istream &operator>>(istream &is,v<T> &v){for(T &in:v)is>>in;return is;}
#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,m=10;
    cin >> n;
    vi a(n);
    cin >> a;

    // last[x]: x が最後に出現した位置
    vi last(m+1,-1);
    // need[x]: x が出現すれば完成する等差数列の始点の最大値
    vi need(m+1,-1);
    int ans=0,l=-1;
    rep(r,n) {
        int y=a[r];
        // 等差数列の始点の最大値を更新
        chmax(l,need[y]);
        // 左端が 0,...,l の区間はすべて良い
        ans+=l+1;
        // x,y,z が等差数列になるような z を登録
        rep1(x,m) {
            int z=2*y-x;
            if (1<=z && z<=m) chmax(need[z],last[x]);
        }
        last[y]=r;
    }
    print(ans);

    return 0;
}
