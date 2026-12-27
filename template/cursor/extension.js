const vscode = require("vscode");

function activate(context) {
    console.log("Template Cursor activated");

    async function moveCursor(editor) {
        if (!editor) return;

        const doc = editor.document;
        if (doc.languageId !== "cpp") return;

        // テンプレート原本は変更しない
        if (doc.fileName.replace(/\\/g, "/").endsWith("/template/temp.cpp")) return;

        // 行末のカーソルマーカーを検索
        const match = /\/\/ CURSOR[ \t]*$/m.exec(doc.getText());
        if (!match) return;

        const start = doc.positionAt(match.index);
        const end = doc.positionAt(match.index + match[0].length);

        // マーカーを削除
        const success = await editor.edit(edit => {
            edit.delete(new vscode.Range(start, end));
        });

        if (!success) return;

        // マーカーがあった位置にカーソルを移動
        editor.selection = new vscode.Selection(start, start);
        editor.revealRange(new vscode.Range(start, start));
    }

    // ファイルを切り替えたとき
    context.subscriptions.push(
        vscode.window.onDidChangeActiveTextEditor(moveCursor)
    );

    // 拡張機能の起動時
    moveCursor(vscode.window.activeTextEditor);
}

module.exports = { activate };
