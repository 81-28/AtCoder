// https://atcoder.jp/contests/abc486/tasks/abc486_a

#include<bits/stdc++.h>
using namespace std;

template<typename T>
using v=vector<T>;

signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n;
    string s;
    cin >> n >> s;
    v<string> a={
        "Alpha",
        "Bravo",
        "Charlie"
    };
    for (char c:s) cout<<a[c-'A']<<' ';

    return 0;
}
