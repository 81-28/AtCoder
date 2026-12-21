// https://atcoder.jp/contests/abc489/tasks/abc489_f

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll
template<typename T>
using v=vector<T>;
using vi=v<int>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define all(v) v.begin(),v.end()

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


string s;
int k,w;
// Wを超える長さの文字列は一括で利用しないため、正確な長さを保持する必要はない（オーバーフロー防止）
const int LIM=11e17;

// 方向0～5の変位はそれぞれ
// (1,0),(0,1),(-1,1),(-1,0),(0,-1),(1,-1)
using S=array<int,6>;

// 文字列を実行したときの動作をまとめた情報
struct Data {
    S cnt={};  // 6方向それぞれにFで進む回数
    int len=0; // 文字列の長さ
    int rot=0; // 実行前から実行後までの回転量（左60度を1とする）
};

// 各文字を単独で実行したときの動作
const Data F={{1,0,0,0,0,0},1,0}; // 正面に1進む
const Data L={{0,0,0,0,0,0},1,1}; // 左に60度回転
const Data R={{0,0,0,0,0,0},1,5}; // 右に60度回転

// aの動作の後にbの動作を行ったときの情報を求める
// 文字列の連結に相当する
Data add(const Data& a,const Data& b) {
    Data res=a;
    // bはaを実行した後の方向から開始するため、bの各方向をa.rotだけ回転させて加算する
    rep(i,6) {
        int j=(i+a.rot)%6;
        res.cnt[j]=min(LIM,res.cnt[j]+b.cnt[i]);
    }
    // 文字列長と回転量を合算
    res.len=min(LIM,a.len+b.len);
    res.rot=(a.rot+b.rot)%6;

    return res;
}

// dp[n]: Fをn回展開した文字列全体の動作
v<Data> dp;

// Fをn回展開した文字列の先頭w文字の動作を求める
Data cnt(int n,int w) {
    if (w==0) return {};
    // 文字列全体が残りw文字以内に収まるなら、展開せずに計算済みの動作をそのまま返す
    if (dp[n].len<=w) return dp[n];

    Data res;
    // n回展開したFは、s中の各Fをn-1回展開したもの
    for (char c:s) {
        // 必要なw文字分の動作を取得できた
        if (res.len==w) break;
        // 残りの文字数を上限として、展開先の動作を取得する
        // 全体が収まる場合はdpから取得され、途中までしか収まらない場合だけさらに再帰する
        if (c=='F') res=add(res,cnt(n-1,w-res.len));
        if (c=='L') res=add(res,L);
        if (c=='R') res=add(res,R);
    }
    return res;
}

signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    cin >> s >> k >> w;
    dp=v<Data>(k+1);
    dp[0]=F;
    rep(i,k)for(char c:s) {
        if (c=='F') dp[i+1]=add(dp[i+1],dp[i]);
        if (c=='L') dp[i+1]=add(dp[i+1],L);
        if (c=='R') dp[i+1]=add(dp[i+1],R);
    }

    // 6方向それぞれに進む回数
    S res=cnt(k,w).cnt;

    // 180度異なる方向の移動回数の差
    vi d={
        res[0]-res[3],
        res[2]-res[5],
        res[4]-res[1]
    };
    // 120度の相殺回数x
    // x>0: (0,2,4)をx回相殺
    // x<0: (1,3,5)を-x回相殺
    int l=-min({res[1],res[3],res[5]});
    int r= min({res[0],res[2],res[4]});

    // 絶対値の差の総和は中央値で最小になる
    sort(all(d));
    int x=clamp(d[1],l,r);
    // 120度の相殺後、180度の相殺を行ったときの残り個数
    int ans=0;
    for (int a:d) ans+=abs(a-x);

    print(ans);

    return 0;
}
