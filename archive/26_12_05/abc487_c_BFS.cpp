// https://atcoder.jp/contests/abc487/tasks/abc487_c

#include<bits/stdc++.h>
using namespace std;

constexpr int INF=numeric_limits<int>::max()/4;
template<typename T>
using v=vector<T>;
using vi=v<int>;
using vvi=v<vi>;
using pii=pair<int,int>;
const pii dir[4]={{-1,0},{0,-1},{1,0},{0,1}};
inline bool OutOfGrid(const pii& p,const pii& rng){return p.first<0||rng.first<=p.first||p.second<0||rng.second<=p.second;}
#define rep(i,n) for(int i=0;i<(int)(n);++i)
template<typename T>inline bool chmin(T& a,const T& b){if(a>b){a=b;return 1;}return 0;}

#define f first
#define s second
// pairの足し算
template<typename F,typename S>
pair<F,S> operator+(const pair<F,S>& a,const pair<F,S>& b){return{a.f+b.f,a.s+b.s};}

template<typename T>
istream &operator>>(istream &is,v<T> &v){for(T &in:v)is>>in;return is;}
#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n;
    cin >> n;
    vvi a(n,vi(n));
    cin >> a;
    v d(2,v(n,vi(n,INF)));
    queue<pair<int,pii>> q;
    d[0][0][0]=1;
    q.push({0,{0,0}});
    while (!q.empty()) {
        auto[b,pos]=q.front();
        q.pop();
        auto[x,y]=pos;
        rep(k,4) {
            auto[nx,ny]=pos+dir[k];
            if (OutOfGrid({nx,ny},{n,n})) continue;
            if (b && a[nx][ny]<=a[x][y]) continue;
            if (!b && a[nx][ny]>=a[x][y]) continue;
            if (chmin(d[!b][nx][ny],d[b][x][y]+1)) q.push({!b,{nx,ny}});
        }
    }
    int ans=min(d[0][n-1][n-1],d[1][n-1][n-1]);
    print(ans==INF?-1:ans);

    return 0;
}
