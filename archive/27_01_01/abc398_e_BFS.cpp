// https://atcoder.jp/contests/abc398/tasks/abc398_e

#include<bits/stdc++.h>
using namespace std;

template<typename T>
using v=vector<T>;
using vi=v<int>;
using vvi=v<vi>;
using pii=pair<int,int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define pb push_back
template<typename T>inline bool chmin(T& a,const T& b){if(a>b){a=b;return 1;}return 0;}

template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n;
    cin >> n;
    vvi g(n);
    set<pii> s;
    rep(i,n)for (int j=i+1; j<n; ++j) s.insert({i,j});
    rep(i,n-1) {
        int x,y;
        cin >> x >> y;
        --x,--y;
        g[x].pb(y);
        g[y].pb(x);
        s.erase({x,y});
    }
    vi d(n,n);
    queue<int> q;
    d[0]=0;
    q.push(0);
    while (q.size()) {
        int pos=q.front();
        q.pop();
        for (int nxt:g[pos]) {
            if (chmin(d[nxt],d[pos]+1)) q.push(nxt);
        }
    }
    rep(i,n)for (int j=i+1; j<n; ++j) {
        if ((d[i]&1)!=(d[j]&1)) continue;
        s.erase({i,j});
    }

    auto say=[&]{
        auto[x,y]=*s.begin();
        print(x+1,y+1);
        s.erase(s.begin());
    };
    if (s.size()&1) {
        print("First");
        say();
    } else {
        print("Second");
    }
    while (1) {
        int x,y;
        cin >> x >> y;
        if (x==-1) return 0;
        --x,--y;
        s.erase({x,y});
        say();
    }

    return 0;
}
