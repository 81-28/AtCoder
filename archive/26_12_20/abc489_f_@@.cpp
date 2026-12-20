// https://atcoder.jp/contests/abc489/tasks/abc489_f

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll
using ull=unsigned long long;
using ld=long double;
constexpr int INF=numeric_limits<int>::max()/4;
const ld PI=acosl(-1);
template<typename T>
using v=vector<T>;
using vi=v<int>;
using vvi=v<vi>;
using vb=v<bool>;
using vvb=v<vb>;
using pii=pair<int,int>;
const pii dir[4]={{-1,0},{0,-1},{1,0},{0,1}};
// const pii dir[8]={{-1,0},{-1,-1},{0,-1},{1,-1},{1,0},{1,1},{0,1},{-1,1}};
inline bool OutOfGrid(const pii& p,const pii& rng){return p.first<0||rng.first<=p.first||p.second<0||rng.second<=p.second;}
inline int ManhattanDist(const pii& a,const pii& b){return abs(a.first-b.first)+abs(a.second-b.second);}
// using mint=modint998244353;
// using mint=modint1000000007;
// using mint=modint;
#define rep(i,n) for(int i=0;i<(int)(n);++i)
#define rep1(i,n) for(int i=1;i<=(int)(n);++i)
#define rrep(i,n) for(int i=(int)(n-1);i>=0;--i)
#define rrep1(i,n) for(int i=(int)(n);i>0;--i)
#define pb push_back
#define all(v) v.begin(),v.end()
#define rall(v) v.rbegin(),v.rend()
#define uniq(v) v.erase(unique(v.begin(),v.end()),v.end()) // sort後に使用する
#define substring(s,l,r) s.substr(l,r-l)
template<typename T>inline bool chmax(T& a,const T& b){if(a<b){a=b;return 1;}return 0;}
template<typename T>inline bool chmin(T& a,const T& b){if(a>b){a=b;return 1;}return 0;}

// `double pow()`では大きい数の時に誤差が発生する オーバーフローに注意 剰余のときは`modint.pow()`で良い
int int_pow(int a,int b) {
    int r=1;
    while(b){if(b&1)r*=a;a*=a;b>>=1;}
    return r;
}
// log(0)=-1
int int_log2(int n) {
    int i=-1;
    for(;n>0;n>>=1)++i;
    return i;
}
// `double log10()`も同様に誤差が発生するので、`to_string(n).size()`が良い

// #define f first
// #define s second
// // pairの足し算
// template<typename F,typename S>
// pair<F,S> operator+(const pair<F,S>& a,const pair<F,S>& b){return{a.f+b.f,a.s+b.s};}
// // pairのデクリメント
// template<typename F,typename S>
// pair<F,S>& operator--(pair<F,S>& p){--p.f;--p.s;return p;}
// // pairと定数の掛け算
// template<typename F,typename S,typename T>
// pair<F,S> operator*(const pair<F,S>& p,const T& a){return{p.f*a,p.s*a};}
// // 定数とpairの掛け算
// template<typename F,typename S,typename T>
// pair<F,S> operator*(const T& a,const pair<F,S>& p){return{a*p.f,a*p.s};}

// AtCoderでは、inもoutもvector,pair,tuple組み合わせて使えない
template<typename T>
istream &operator>>(istream &is,v<T> &v){for(T &in:v)is>>in;return is;}
template<typename T>
ostream &operator<<(ostream &os,const v<T> &v){for(int i=0;i<(int)v.size();++i)os<<(i?" ":"")<<v[i];return os;}
template<typename F,typename S>
istream &operator>>(istream &is,pair<F,S> &p){is>>p.first>>p.second;return is;}
template<typename F,typename S>
ostream &operator<<(ostream &os,const pair<F,S> &p){os<<p.first<<' '<<p.second;return os;}
template<typename... Args>
istream &operator>>(istream &is,tuple<Args...> &t){apply([&is](auto&... args){((is>>args),...);},t);return is;}
template<typename... Args>
ostream &operator<<(ostream &os,const tuple<Args...> &t){apply([&os](const auto&... args){int i=0;((os<<(i++?" ":"")<<args),...);},t);return os;}
#define endl '\n' // flushしたい場合は無効化
void print(){cout<<endl;}
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}
#define YesNo(x) print(x?"Yes":"No")

template<typename T>
T sum(const v<T>& v){return accumulate(v.begin(),v.end(),T{});}
template<typename T>
T prod(const v<T>& v){return accumulate(v.begin(),v.end(),T{1},multiplies{});}
template<typename T>
T xor_sum(const v<T>& v){return accumulate(v.begin(),v.end(),T{},bit_xor{});}
template<typename T>
T max(const v<T>& v){return *max_element(v.begin(),v.end());}
template<typename T>
T min(const v<T>& v){return *min_element(v.begin(),v.end());}

// 区間のクエリが必要ならセグ木使う
// 値の範囲が大きい→座標圧縮で解けないかを考える

// 大量に要素を追加する場合、reserve(n)で、再確保・再ハッシュを減らして高速化
// vector/string/unordered_map/unordered_setで使用可能（map/setは不可）
// nは追加後の想定要素数。過剰確保に注意。size()は変わらない

void solve() {
}

// LFで進んだ位置を(0,1)とする
// {(1,0),(0,1),(-1,1),(-1,0),(0,-1),(1,-1)}
using S=array<int,6>;
const S e={0,0,0,0,0,0};
const S f={1,0,0,0,0,0};
// 回転
S rot(const S& a,int l,int r) {
    S res=e;
    rep(i,6) res[i]=a[(i+l-r+6)%6];
    return res;
}
S add(const S& a,const S& b) {
    S res=e;
    rep(i,6) res[i]=a[i]+b[i];
    return res;
}

string s;
int k;
v<pair<S,int>> m;
// n階層で{それぞれの向きのカウント,文字数}
// 全体でw文字以内
pair<S,int> cnt(int n,int w) {
    if (m[n].second!=-1 || m[n].second>=w) return m[n];
    if (n==k+1) return {f,1};
    int l=0,r=0;
    S res=e;
    int len=0;
    for (char c:s) {
        if (c=='F') {
            auto[arr,siz]=cnt(n+1,w-len);
            len+=siz;
            res=add(res,rot(arr,l,r));
        }
        if (c=='L') {
            ++l;
            ++len;
        }
        if (c=='R') {
            ++r;
            ++len;
        }
        if (len==w) break;
    }
    return m[n]={res,len};
}

signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    // w文字で6種類の進む操作がそれぞれ何回か数えて、相殺されないのを消す必要あり
    // ↑組み合わせて消せるから違うかも
    int w;
    cin >> s >> k >> w;
    m=v<pair<S,int>>(k,{e,-1});
    S res=cnt(0,w).first;
    int ans=0;
    rep(i,3) ans+=abs(res[i]-res[i+3]);
    print(ans);

    return 0;
}
