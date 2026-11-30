// https://atcoder.jp/contests/abc244/tasks/abc244_c

#include<bits/stdc++.h>
using namespace std;

template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n;
    cin >> n;
    set<int> s;
    for (int i=2; i<n*2+2; ++i) s.insert(i);
    print(1);
    while (n--) {
        int a;
        cin >> a;
        s.erase(a);
        print(*s.begin());
        s.erase(s.begin());
    }

    return 0;
}
