// https://atcoder.jp/contests/abc490/tasks/abc490_g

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
#define pb push_back
#define all(v) v.begin(),v.end()
template<typename T>inline bool chmin(T& a,const T& b){if(a>b){a=b;return 1;}return 0;}

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


struct B {
    int l;      // 塊の左端の色の添字
    int n;      // 塊に含まれる人数
    int s;      // 最適な開始座標
    int cost;   // 最小移動距離
};

signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n;
    cin >> n;
    vvi g(8),ps(8);
    rep(i,n) {
        int x,c;
        cin >> x >> c;
        g[--c].pb(x);
    }
    vi a;
    rep(c,8) {
        if (g[c].empty()) continue;
        a.pb(c);
        sort(all(g[c]));
        // 連続する座標への配置を、中央値への移動に変換
        int m=g[c].size();
        ps[c]=vi(m+1);
        rep(j,m) {
            g[c][j]-=j;
            ps[c][j+1]=ps[c][j]+g[c][j];
        }
    }

    unordered_map<int,B> memo(110000);
    // a[l,r) の色を隙間なく並べた塊を作る
    auto make=[&](int l,int r)->B {
        int key=0,len=0;
        int lo=INF,hi=-INF;
        int off[8];
        for (int i=l;i<r;++i) {
            int c=a[i];
            // 色の並び順をメモ化のキーにする
            key=key*9+c+1;
            // この色より左側にいる人数
            off[i]=len;
            lo=min(lo,g[c].front()-len);
            hi=max(hi,g[c].back()-len);
            len+=g[c].size();
        }
        if (memo.count(key)) {
            B b=memo[key];
            b.l=l;
            return b;
        }
        // 塊全体の中央値を二分探索
        int ng=lo-1,ok=hi;
        while (ok-ng>1) {
            int mid=ng+(ok-ng)/2;
            int cnt=0;
            // mid以下の変換後の座標の個数
            for (int i=l;i<r;++i) {
                int c=a[i];
                cnt+=upper_bound(all(g[c]),mid+off[i]) - g[c].begin();
            }
            if (cnt>len/2) ok=mid;
            else ng=mid;
        }
        // 累積和を用いて移動距離を計算
        int cost=0;
        for (int i=l;i<r;++i) {
            int c=a[i];
            int t=ok+off[i];
            int m=g[c].size();
            int j=lower_bound(all(g[c]),t) - g[c].begin();
            cost+=t*j-ps[c][j];                 // 左側
            cost+=ps[c][m]-ps[c][j]-t*(m-j);    // 右側
        }
        B b={l,len,ok,cost};
        memo[key]=b;
        return b;
    };

    int ans=INF;
    do {
        v<B> st;
        rep(i,a.size()) {
            B b=make(i,i+1);
            // 左の塊と重なる間は結合する
            while (!st.empty() && st.back().s+st.back().n>b.s) {
                int l=st.back().l;
                st.pop_back();
                b=make(l,i+1);
            }
            st.pb(b);
        }
        int res=0;
        for (auto& b:st) res+=b.cost;
        chmin(ans,res);

    } while (next_permutation(all(a)));
    print(ans);

    return 0;
}
