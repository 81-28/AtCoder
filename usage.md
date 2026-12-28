# 競プロ環境 備忘録

## ファイル作成

```bash
new abc123_d  # 1問
new abc123    # 全問題
new abc123 4  # A〜D
new URL       # URLから作成
new test      # URLなし
new undo      # 直前の作成を取り消す
new help      # ヘルプ
```

サンプルはバックグラウンドで自動取得。未取得ならテスト時に取得する。
キャッシュは7日間未使用で自動削除（次回取得・テスト時）。

## ショートカット

| キー | 操作 |
|---|---|
| Ctrl + Shift + B | コンパイル（ソースと同じフォルダに a.out） |
| F6 | コンパイル・サンプルテスト |
| F7 | コンパイル・in.txt で実行 |
| F8 | コンパイル・全サンプルACならコードをコピー |
| Shift + F8 | テストせずコードをコピー |

緑色の `READY TO SUBMIT` が出たら、ブラウザで貼り付けて提出する。
赤色は失敗、黄色はテスト省略。緑色でも本番ACを保証するわけではない。

## サンプル取得にログインが必要な場合のみ

公開済みの問題では通常不要。ブラウザで提出するため、提出用のCookie更新も不要。

1. ChromeでAtCoderにログインする。
2. AtCoderのページで F12 → Application（アプリケーション）→ Storage → Cookies → `https://atcoder.jp` を開く。
3. `REVEL_SESSION` の Value（値）をコピーする。
4. WSLで `aclogin --tools oj` を実行し、求められたらコピーした値を貼り付ける。
5. `oj login https://atcoder.jp/` でログイン状態を確認し、再度テストする。

Cookieの値は他人に共有しない。
