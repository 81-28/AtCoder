// https://atcoder.jp/contests/abc486/tasks/abc486_b

#include<bits/stdc++.h>
using namespace std;

template<typename T>
using v=vector<T>;
using vi=v<int>;
using pii=pair<int,int>;
#define all(v) v.begin(),v.end()

template<typename T>
istream &operator>>(istream &is,v<T> &v){for(T &in:v)is>>in;return is;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,m;
    cin >> n >> m;
    vi a(n);
    cin >> a;
    set<int> s(all(a));
    v<pii> p(m);
    for (auto&[x,y]:p) {
        cin >> x >> y;
        s.erase(x);
        s.insert(y);
    }
    for (auto it=s.begin(); it!=s.end(); ++it) {
        cout<<*it<<' ';
    }

    return 0;
}
