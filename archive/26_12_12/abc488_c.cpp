// https://atcoder.jp/contests/abc488/tasks/abc488_c

#include<bits/stdc++.h>
using namespace std;

template<typename T>
using v=vector<T>;
using vi=v<int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
template<typename T>inline bool chmin(T& a,const T& b){if(a>b){a=b;return 1;}return 0;}

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n;
    string s;
    cin >> n >> s;
    vi sm(n+1,0);
    rep(i,n) sm[i+1]=sm[i]+(s[i]-'0');
    int l=sm[n];
    int ans=n;
    rep(i,n+1-l) {
        int cnt=sm[i+l]-sm[i];
        chmin(ans,l-cnt);
    }
    print(ans);

    return 0;
}
