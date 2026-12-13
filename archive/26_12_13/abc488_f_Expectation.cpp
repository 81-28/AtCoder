// https://atcoder.jp/contests/abc488/tasks/abc488_f

#include<bits/stdc++.h>
using namespace std;
#include<atcoder/all>
using namespace atcoder;

template<typename T>
using v=vector<T>;
using pii=pair<int,int>;
using mint=modint998244353;
#define rep1(i,n) for(int i=1;i<=(int)(n);++i)

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n;
    cin >> n;
    // q[i]:iが一度も出現しない確率
    v<mint> q(2*n+1,1);
    // 同じカードの表裏に書かれた異なる整数の組
    // 同じ組を複数回補正しないようにsetで管理する
    set<pii> st;
    rep1(i,n) {
        int a,b;
        cin >> a >> b;
        if (a==b) {
            q[a]=0;
        } else {
            q[a]/=2;
            q[b]/=2;
            if (a>b) swap(a,b);
            st.insert({a,b});
        }
    }
    mint sm=0,ans=0;

    // 各整数の出現が互いに独立であると仮定してE[X^2]を求める
    // E[X^2] = E[X]^2 + V[X]
    rep1(i,n*2) {
        // 整数iが出現する確率
        mint p=1-q[i];
        // 期待値 E[X] = Σp[i]
        sm+=p;
        // 分散 V[X] = Σp[i](1-p[i])
        ans+=p*q[i];
    }
    // 期待値の二乗を加える
    ans+=sm*sm;
    // 同じカードに書かれた整数の組は独立ではないため補正する
    for (auto[a,b]:st){
        // a,bが両方とも出現しないことはあり得ない
        // 独立と仮定した際に余分に加えたq[a]*q[b]を引く
        // X^2の展開では(a,b)と(b,a)があるため2倍する
        ans-=2*q[a]*q[b];
    }
    print(ans.val());

    return 0;
}
