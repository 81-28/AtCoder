// ラムダ式チートシート (C++14 / 20 / 23)
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int,int>;
#define all(a) (a).begin(), (a).end()

int main() {
    int a = 10, b = 20;

    // ===== 早見表 =====
    {
        // 関数：[] キャプチャなし、[&] 参照キャプチャ
        // -> 型 は省略可。引数なし・-> 型 などの指定なしなら () も省略可。
        auto f = [](int x) -> int { return x*2; }; // f(3)
        auto g = [&](int x) { return x+a; };      // g(3)
        auto h = [&] { return a; };               // h()

        // 即時実行：末尾の () に引数を渡す
        int x = [&](int i) { return a+i; }(3);
        int y = [&] { return a; }();

        // sort：true なら x が y より前（<=, >= は不可）
        // 同値の元の順序を維持したいなら stable_sort
        vector<pii> p = {{1,3}, {2,1}, {1,1}};
        sort(all(p), [](const pii& x, const pii& y) {
            if (x.second != y.second) return x.second < y.second;
            return x.first < y.first;
        });

        // 再帰（C++14～）：-> 型 は省略できる場合もあるが、原則明示。
        auto dfs = [&](auto&& self, int u) -> void {
            if (u > 0) self(self, u-1);
        };
        dfs(dfs, 3);

#if defined(__cpp_explicit_this_parameter)
        // 再帰（C++23～、対応コンパイラが必要）：同様に -> 型 を明示。
        auto dfs23 = [&](this auto&& self, int u) -> void {
            if (u > 0) self(u-1);
        };
        dfs23(3);
#endif
        // 値を返す再帰なら -> int など、返さないなら -> void。
    }

    // ===== 詳細な使用例 =====
    // 基本: [キャプチャ](引数) -> 戻り値の型 { 処理 }
    auto add = [](int x, int y) -> int { return x + y; };
    auto square = [](int x) { return x * x; }; // 戻り値の型は省略可能
    auto hello = [] { return 1; };           // 引数なしなら () も省略可能
    int x = add(a, b);

    // キャプチャ: 外側のローカル変数を利用する
    auto f1 = [a] { return a; };             // 値: 定義時のコピー
    auto f2 = [&a] { return a; };            // 参照: 現在の値
    auto f3 = [=] { return a + b; };         // 必要な変数を値キャプチャ
    auto f4 = [&] { return a + b; };         // 必要な変数を参照キャプチャ
    auto f5 = [a, &b] { return a + b; };     // 個別指定
    auto f6 = [&, a] { return a + b; };      // a だけ値、他は参照
    auto f7 = [=, &b] { return a + b; };      // b だけ参照、他は値
    auto f8 = [s = a + b] { return s; };     // 初期化キャプチャ (C++14)
    auto inc = [&] { ++a; };                 // 外側の変数を更新
    auto counter = [a]() mutable { return ++a; }; // コピーを更新
    inc();
    // 注意: 参照先の寿命を超えて参照キャプチャを使用しない。

    // 即時実行: 末尾の () で呼び出し、結果を保持する
    const int ans = [&] {
        if (a > b) return a - b;
        return b - a;
    }();
    int product = [](int x, int y) { return x * y; }(3, 5);
    [&] { if (a == b) return; ++a; }(); // return はラムダ内だけを終了

    // ジェネリックラムダ (C++14): 引数の型を自動推論
    auto sum = [](auto x, auto y) { return x + y; };
    auto chmin = [](auto& x, const auto& y) {
        if (x <= y) return false;
        x = y;
        return true;
    };
    chmin(a, b);

    // sort: true なら x を y より前に置く (<= は不可)
    vector<pii> p = {{1, 3}, {2, 1}, {3, 1}};
    sort(all(p), [](const pii& x, const pii& y) {
        if (x.second != y.second) return x.second < y.second;
        return x.first > y.first;
    });

    // priority_queue: true なら x の優先度が y より低い
    auto cmp = [](const pii& x, const pii& y) {
        return x.second > y.second; // second が最小の要素が top
    };
    priority_queue<pii, vector<pii>, decltype(cmp)> pq(cmp);
    pq.push({1, 3});

    // STL: 条件・変換処理を直接渡す
    vector<int> v = {1, 2, 3, 4};
    int cnt = count_if(all(v), [](int x) { return x % 2 == 0; });
    auto it = find_if(all(v), [](int x) { return x > 2; });
    bool ok = all_of(all(v), [](int x) { return x > 0; });
    bool any = any_of(all(v), [](int x) { return x < 0; });
    transform(all(v), v.begin(), [](int x) { return x * 2; });
#if __cplusplus >= 202002L
    erase_if(v, [](int x) { return x < 0; }); // C++20
#endif

    // 二分探索: 単調な判定関数を切り出す
    ll k = 30;
    auto check = [&](ll mid) { return mid * mid >= k; };
    ll ng = 0, yes = 100; // check(ng)==false, check(yes)==true
    while (yes - ng > 1) {
        ll mid = ng + (yes - ng) / 2;
        if (check(mid)) yes = mid;
        else ng = mid;
    }

    // 再帰: 戻り値の型を明示すると型推論の問題を避けやすい
    // C++14: 自分自身を引数に渡す
    auto fact = [](auto&& self, int n) -> ll {
        if (n <= 1) return 1;
        return n * self(self, n - 1);
    };
    ll r1 = fact(fact, 5);

    // C++11: std::function (型消去によるオーバーヘッドがあり得る)
    function<ll(int)> fact2 = [&](int n) -> ll {
        if (n <= 1) return 1;
        return n * fact2(n - 1);
    };
    ll r2 = fact2(5);

#if defined(__cpp_explicit_this_parameter)
    // C++23: 明示的オブジェクト引数 (対応コンパイラが必要)
    auto fact3 = [](this auto&& self, int n) -> ll {
        if (n <= 1) return 1;
        return n * self(n - 1);
    };
    ll r3 = fact3(5);
#endif

    // 木 DFS / 木 DP: 部分木サイズ (無向木を前提とする)
    vector<vector<int>> g = {{1, 2}, {0}, {0}};
    vector<int> sz(g.size());
    auto dfs = [&](auto&& self, int u, int par) -> int {
        sz[u] = 1;
        for (int to : g[u]) {
            if (to == par) continue;
            sz[u] += self(self, to, u);
        }
        return sz[u];
    };
    dfs(dfs, 0, -1);

    // 型: auto はクロージャ型、-> int は戻り値の型
    auto fn = [](int x) -> int { return x * 2; };
    function<int(int)> wrapped = fn; // 異なる callable を格納可能
    int (*ptr)(int) = fn;            // キャプチャなしなら関数ポインタに変換可能

    assert(ans == 9 && product == 15 && yes == 6);
    assert(r1 == 120 && r2 == 120 && sz[0] == 3);
}
