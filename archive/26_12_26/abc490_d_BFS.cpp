// https://atcoder.jp/contests/abc490/tasks/abc490_d

#include<bits/stdc++.h>
using namespace std;

constexpr int INF=numeric_limits<int>::max()/2;
template<typename T>
using v=vector<T>;
using vi=v<int>;
using vb=v<bool>;
using pii=pair<int,int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define pb push_back
template<typename T>inline bool chmin(T& a,const T& b){if(a>b){a=b;return 1;}return 0;}

template<typename T>
istream &operator>>(istream &is,v<T> &v){for(T &in:v)is>>in;return is;}
#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,m,y;
    vi p(8);
    cin >> n >> m >> y >> p;
    v g(n,v<pii>());
    while (m--) {
        int u,v,c;
        cin >> u >> v >> c;
        --u,--v,--c;
        g[v].pb({u,c});
        g[u].pb({v,c});
    }

    int mx=1<<8;
    int ans=INF;
    // 買い方
    rep(k,mx) {
        vb b(8,0);
        int sm=0;
        rep(i,8) {
            if (!((k>>i)&1)) continue;
            sm+=p[i];
            b[i]=1;
        }
        if (sm>y) continue;
        vi d(n,INF);
        queue<int> q;
        d[0]=0;
        q.push(0);
        while (!q.empty()) {
            int pos=q.front();
            q.pop();
            for (auto[nxt,c]:g[pos]) {
                if (!b[c]) continue;
                if (chmin(d[nxt],d[pos]+1)) q.push(nxt);
            }
        }
        chmin(ans,d[n-1]);
    }
    print(ans==INF?-1:ans);

    return 0;
}
