// https://atcoder.jp/contests/abc490/tasks/abc490_e

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll
template<typename T>
using v=vector<T>;
using vi=v<int>;
using pii=pair<int,int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define pb push_back

#define f first
#define s second

template<typename T>
istream &operator>>(istream &is,v<T> &v){for(T &in:v)is>>in;return is;}
#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,k;
    cin >> n >> k;
    vi a(n);
    cin >> a;
    // {開始位置,回数}
    deque<pii> q;
    int cnt=0,ans=0;
    rep(i,n) {
        while (!q.empty() && i-q.front().f >= k) {
            cnt-=q.front().s;
            q.pop_front();
        }
        while (cnt>a[i]) {
            int d=min(cnt-a[i],q.front().s);
            cnt-=d;
            q.front().s-=d;
            if (q.front().s==0) q.pop_front();
        }
        while (cnt<a[i]) {
            int d=a[i]-cnt;
            q.pb({i,d});
            ans+=d;
            cnt+=d;
        }
    }
    print(ans);

    return 0;
}
