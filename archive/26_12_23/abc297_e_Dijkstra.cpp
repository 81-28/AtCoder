// https://atcoder.jp/contests/abc297/tasks/abc297_e

#include<bits/stdc++.h>
using namespace std;

using ll=long long;
#define int ll
template<typename T>
using v=vector<T>;
using vi=v<int>;
#define pb push_back

template<typename T>
istream &operator>>(istream &is,v<T> &v){for(T &in:v)is>>in;return is;}
#define endl '\n' // flushしたい場合は無効化
template<typename Head,typename... Tail>
void print(const Head &head,const Tail &... tail){cout<<head;((cout<<' '<<tail),...);cout<<endl;}


signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

    int n,k;
    cin >> n >> k;
    vi a(n);
    cin >> a;
    unordered_map<int,bool> b;
    priority_queue<int,vi,greater<>> q;
    b[0]=1;
    q.push(0);
    int cnt=0;
    while (!q.empty()) {
        int pos=q.top();
        q.pop();
        if (cnt++==k) {
            print(pos);
            return 0;
        }
        for (int val:a) {
            int nxt=pos+val;
            if (b[nxt]) continue;
            b[nxt]=1;
            q.push(nxt);
        }
    }

    return 0;
}
