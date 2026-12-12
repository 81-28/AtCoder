// https://atcoder.jp/contests/abc488/tasks/abc488_b

#include<bits/stdc++.h>
using namespace std;

template<typename T>
using v=vector<T>;
using vi=v<int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    string s;
    cin >> s;
    vi cnt(26,0);
    for (char c:s) ++cnt[c-'a'];
    rep(i,26) {
        if (!cnt[i]) continue;
        cout<<char('a'+i);
    }

    return 0;
}
