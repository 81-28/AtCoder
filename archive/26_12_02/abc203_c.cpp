// https://atcoder.jp/contests/abc203/tasks/abc203_c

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
#define all(v) v.begin(),v.end()
#define uniq(v) v.erase(unique(v.begin(),v.end()),v.end()) // sort後に使用する

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,k;
    cin >> n >> k;
    v<pii> p(n);
    vi aa={0};
    for (auto&[a,b]:p) {
        cin >> a >> b;
        aa.pb(a);
    }
    sort(all(aa)),uniq(aa);
    int l=aa.size();
    unordered_map<int,int> idx;
    rep(i,l) idx[aa[i]]=i;
    vi sm(l,0);
    for (auto[a,b]:p) sm[idx[a]]+=b;
    rep(i,l-1) sm[i+1]+=sm[i];

    int r=0;
    while (1) {
        auto it=upper_bound(all(aa),k);
        --it;
        int i=idx[*it];
        int add=sm[i]-r;
        if (!add) break;
        r=sm[i];
        k+=add;
    }
    print(k);

    return 0;
}
