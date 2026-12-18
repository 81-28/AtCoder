// https://atcoder.jp/contests/tessoku-book/tasks/tessoku_book_as

#include<bits/stdc++.h>
using namespace std;

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}
#define YesNo(x) print(x?"Yes":"No")

map<char,int> m={{'W',0},{'R',1},{'B',2},};

signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n;
    char c;
    string s;
    cin >> n >> c >> s;
    int sm=0;
    for (char cc:s) sm+=m[cc];
    YesNo(sm%3==m[c]);

    return 0;
}
