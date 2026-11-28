// https://paiza.jp/works/mondai/vantan_2021/vantan_2021__q4_knn

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll
template<typename T>
using v=vector<T>;
using vi=v<int>;
using pii=pair<int,int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define all(v) v.begin(),v.end()

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n;
    cin >> n;
    v<tuple<int,int,int>> t(n);
    for (auto&[x,y,c]:t) cin >> x >> y >> c;
    int xx,yy;
    cin >> xx >> yy;
    // {距離^2,クラス}
    v<pii> p(n);
    rep(i,n) {
        auto[x,y,c]=t[i];
        auto&[d,cc]=p[i];
        d=(x-xx)*(x-xx)+(y-yy)*(y-yy);
        cc=c;
    }
    sort(all(p));

    // クラスの個数
    unordered_map<int,int> cnt;
    // 最大値,そのクラス
    int mx=0,cc=-1;
    vi ans(n);
    rep(i,n) {
        auto[d,c]=p[i];
        ++cnt[c];
        if (cnt[c]>mx || (cnt[c]==mx&&c<cc)) {
            mx=cnt[c];
            cc=c;
        }
        ans[i]=cc;
    }
    int q;
    cin >> q;
    while (q--) {
        int k;
        cin >> k;
        print(ans[--k]);
    }

    return 0;
}
