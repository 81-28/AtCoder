// https://atcoder.jp/contests/abc486/tasks/abc486_c

#include<bits/stdc++.h>
using namespace std;

template<typename T>
using v=vector<T>;
using vb=v<bool>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,k;
    string s;
    cin >> n >> k >> s;
    int ans=0;
    vb b(n,0);
    rep(i,n) {
        if (s[i]=='.') continue;
        if (b[i]) continue;
        for (int j=i+k; j<n && s[j]=='o' && !b[j]; j+=k) {
            b[j]=1;
        }
        ++ans;
    }
    print(ans);

    return 0;
}
