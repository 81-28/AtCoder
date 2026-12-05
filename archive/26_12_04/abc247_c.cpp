// https://atcoder.jp/contests/abc247/tasks/abc247_c

#include<bits/stdc++.h>
using namespace std;

void s(int n) {
    if (!n) return;
    s(n-1);
    cout<<n<<' ';
    s(n-1);
}

signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n;
    cin >> n;
    s(n);

    return 0;
}
