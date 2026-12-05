// https://atcoder.jp/contests/abc487/tasks/abc487_f

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll
constexpr int INF=numeric_limits<int>::max()/4;
template<typename T>
using v=vector<T>;
using vi=v<int>;
using vvi=v<vi>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define rep1(i,n) for(int i=1;i<=(int)(n);++i)
#define pb push_back
#define all(v) v.begin(),v.end()
template<typename T>inline bool chmin(T& a,const T& b){if(a>b){a=b;return 1;}return 0;}

template<typename T>
istream &operator>>(istream &is,v<T> &v){for(T &in:v)is>>in;return is;}
#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,k;
    cin >> n >> k;
    vvi g(n);
    rep(i,n-1) {
        int x,y;
        cin >> x >> y;
        --x,--y;
        g[x].pb(y);
        g[y].pb(x);
    }
    vi c(n);
    cin >> c;

    vi par(n,-1),ord,dist(n,n);
    queue<int> q;
    q.push(0);
    dist[0]=0;
    while (!q.empty()) {
        int pos=q.front();
        q.pop();
        ord.pb(pos);
        for (int nxt:g[pos]) {
            if (chmin(dist[nxt],dist[pos]+1)) q.push(nxt);
        }
    }

    // dp[i][j]:親との辺をj:0親,1自分 が塗る場合の最小コスト
    vvi dp(n,vi(2,INF));
    for (int i=n-1; i>=0; --i) {
        int s=0;
        vi d;
        int pos=ord[i];
        for (int nxt:g[pos]) {
            if (dist[nxt]+1==dist[pos]) continue;
            // 全部、子が親に向かった辺を塗る
            s+=dp[nxt][1];
            // 自分が塗った時のコスト差
            d.pb(dp[nxt][0]-dp[nxt][1]);
        }
        sort(all(d));
        dp[pos]={s,s+c[pos]};
        rep1(x,d.size()) {
            s+=d[x-1];
            // 親が塗る
            chmin(dp[pos][0],s+c[pos]*((x+k-1)/k));
            // 自分が塗る
            chmin(dp[pos][1],s+c[pos]*((x+k)/k));
        }
    }
    print(dp[0][0]);

    return 0;
}
