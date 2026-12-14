// https://atcoder.jp/contests/abc200/tasks/abc200_d

#include<bits/stdc++.h>
using namespace std;

template<typename T>
using v=vector<T>;
using vi=v<int>;
using vvi=v<vi>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define pb push_back

template<typename T>
istream &operator>>(istream &is,v<T> &v){for(T &in:v)is>>in;return is;}
#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}
#define YesNo(x) print(x?"Yes":"No")


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,m=200;
    cin >> n;
    vi a(n);
    cin >> a;
    // dp[i]:余りがiとなる選び方
    vvi dp(m);
    dp[0]={0};
    rep(i,n) {
        if (dp[0].size()>1) {
            YesNo(1);
            print(1,i+1);
            int l=dp[0].size();
            cout<<l<<' ';
            for (int q=1; q<l; ++q) cout<<dp[0][q]<<' ';
            print(i+1);
            return 0;
        }
        vvi ndp=dp;
        rep(j,m) {
            int k=(j-(a[i]%m)+m)%m;
            if (!dp[k].size()) continue;
            vi p=dp[k];
            p.pb(i+1);
            if (dp[j].size()>1) {
                YesNo(1);
                rep(k,2) {
                    int l=p.size();
                    cout<<l-1;
                    for (int q=1; q<l; ++q) cout<<' '<<p[q];
                    cout<<endl;
                    p=move(dp[j]);
                }
                return 0;
            }
            ndp[j]=move(p);
        }
        dp=move(ndp);
    }
    YesNo(0);

    return 0;
}
