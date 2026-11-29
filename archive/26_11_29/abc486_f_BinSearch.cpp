// https://atcoder.jp/contests/abc486/tasks/abc486_f

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll
constexpr int INF=numeric_limits<int>::max()/4;
template<typename T>
using v=vector<T>;
using pii=pair<int,int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define pb push_back
#define all(v) v.begin(),v.end()

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


// 追加コストの範囲[l,r]
v<pii> costs;

// コストがx以下の数を作る時の{追加数,合計コスト}
pair<int,__int128> cal(const int& x) {
    int cnt=0;
    __int128 cost=0;
    for (auto[a,b]:costs) {
        if (x<a) continue;
        // コストがx以下となる範囲[a,r]
        int r=min(b,x);
        // 追加できる種類数
        int k=r-a+1;
        cnt+=k;
        cost+=(__int128)(a+r)*k/2;
    }
    return {cnt,cost};
}

void solve() {
    int n,m;
    cin >> n >> m;
    v<pii> p(n);
    for (auto&[a,b]:p) cin >> a >> b;
    sort(all(p));
    // 要素の間を領域とする
    p.pb({INF,0});

    // {元の数,残り個数}
    stack<pii> st;
    costs.clear();
    // 追加コストの区間を列挙
    rep(i,n) {
        auto[a,b]=p[i];
        auto[aa,bb]=p[i+1];
        if (b>1) st.push({a,b-1});
        // [a+1,aa)を昇順に埋める
        int x=a+1;
        while (x<aa && !st.empty()) {
            // 最も近い整数を使う
            auto&[num,cnt]=st.top();
            int k=min(cnt,aa-x);
            costs.pb({x-num,x+k-1-num});
            x+=k;
            cnt-=k;
            if (cnt==0) st.pop();
        }
    }

    // コストがl以下のものを全て追加できる最大のl
    // [l,r)
    int l=0,r=m+1;
    while (l+1<r) {
        int mid=(l+r)/2;
        if (cal(mid).second<=m) l=mid;
        else r=mid;
    }
    auto[cnt,cost]=cal(l);
    int ans=n+cnt;
    m-=cost;
    // 余りでコストl+1のものを追加
    ans+=m/(l+1);
    print(ans);
}

signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
    cout<<fixed<<setprecision(16);

    int t;
    cin >> t;
    while (t--) solve();

    return 0;
}
