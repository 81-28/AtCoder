// https://atcoder.jp/contests/abc487/tasks/abc487_d

#include<bits/stdc++.h>
using namespace std;

template<typename T>
using v=vector<T>;
using pii=pair<int,int>;
#define pb push_back
#define all(v) v.begin(),v.end()
#define uniq(v) v.erase(unique(v.begin(),v.end()),v.end()) // sort後に使用する

#define f first
#define s second

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,m;
    cin >> n >> m;
    v<pii> p(n),q(m);
    for (auto&[x,y]:p) cin >> x >> y;
    for (auto&[x,y]:q) cin >> x >> y;
    sort(all(p)),sort(all(q));

    v<pii> a={
        {q[0].f-p[0].f,q[0].s-p[0].s},
        {q[m-1].f-p[n-1].f,q[m-1].s-p[n-1].s}
    };
    sort(all(a)),uniq(a);

    v<pii> b;
    for (auto[x,y]:p) {
        for (auto[r,c]:a) b.pb({x+r,y+c});
    }
    sort(all(b)),uniq(b);

    if (b==q) {
        print(a.size());
        for (auto[r,c]:a) print(r,c);
    } else print(-1);

    return 0;
}
