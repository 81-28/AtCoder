// https://atcoder.jp/contests/abc487/tasks/abc487_e

#include<bits/stdc++.h>
using namespace std;
#include<atcoder/all>
using namespace atcoder;

using ll=long long;
#define int ll
using mint=modint998244353;

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


// 10^d ≡ 1 (mod n) となる最小の正整数 d
int order(int n) {
    if(gcd(n,10LL)!=1) return -1;
    int r=10%n,d=1;
    while(r!=1){
        r=r*10%n;
        ++d;
    }
    return d;
}

signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int a,b,k;
    cin >> a >> b >> k;
    int aa=order(a),bb=order(b);

    if (aa==-1) {
        print(-1);
        return 0;
    }

    int d=aa*k;
    if(bb!=-1){
        // q個に1個がBでも割り切れる
        int q=bb/gcd(aa,bb);

        if(q==1){
            print(-1);
            return 0;
        }

        // 除外する個数を加える
        d+=aa*((k-1)/(q-1));
    }
    print((mint(10).pow(d)-1).val());

    return 0;
}
