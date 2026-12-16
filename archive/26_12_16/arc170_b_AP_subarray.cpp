// https://atcoder.jp/contests/arc170/tasks/arc170_b

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll
template<typename T>
using v=vector<T>;
using vi=v<int>;
using vb=v<bool>;
using vvb=v<vb>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define rep1(i,n) for(int i=1;i<=(int)(n);++i)

template<typename T>
istream &operator>>(istream &is,v<T> &v){for(T &in:v)is>>in;return is;}
#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,m=10;
    cin >> n;
    vi a(n);
    cin >> a;
    int ans=n*(n+1)/2;
    // 長さm*2+1の範囲には、同じ数が3つ必ず含まれるので、良くなる
    rep(l,n) {
        // 1つでも良いがあったら、もう満たされる
        bool ok=0;
        // b[i][j]:i,jの順で現れる組みが存在するかどうか
        // i=0だと初出
        vvb b(m+1,vb(m+1,0));
        for (int r=l; r<min(l+m*2,n); ++r) {
            rep1(i,m) {
                rep1(j,m) {
                    if (!b[i][j]) continue;
                    if (a[r]-j==j-i) {
                        ok=1;
                        break;
                    }
                }
                if (ok) break;
            }
            if (ok) break;
            rep1(i,m) {
                if (b[0][i]) b[i][a[r]]=1;
            }
            b[0][a[r]]=1;
            if (!ok) --ans;
        }
    }
    print(ans);

    return 0;
}
