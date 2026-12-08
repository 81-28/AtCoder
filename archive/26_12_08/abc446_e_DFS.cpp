// https://atcoder.jp/contests/abc446/tasks/abc446_e

#include<bits/stdc++.h>
using namespace std;

template<typename T>
using v=vector<T>;
using vi=v<int>;
using vvi=v<vi>;
#define rep(i,n) for(int i=0;i<(int)(n);++i)

#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


int m,a,b;
// 0:未訪問,1:訪問済み,2:訪問済みで、mの倍数にたどり着く
vvi d;
int dfs(int i,int j) {
    if (d[i][j]) return d[i][j];
    if (!(i%m)) return d[i][j]=2;
    if (!(j%m)) return d[i][j]=2;
    d[i][j]=1;
    int x=j;
    int y=(a*j+b*i)%m;
    int res=dfs(x,y);
    return d[i][j]=max(d[i][j],res);
}

signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    cin >> m >> a >> b;
    d=vvi(m,vi(m,0));
    int ans=0;
    rep(i,m)rep(j,m) ans+=dfs(i,j)==1;
    print(ans);

    return 0;
}
