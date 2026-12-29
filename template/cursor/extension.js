const vscode = require("vscode");
const path = require("path");
const os = require("os");

const ROOT = path.join(os.homedir(), "_ac", "_AtCoder");

function activate(context) {
    console.log("Template Cursor activated");

    // カーソルの自動移動
    async function moveCursor(editor) {
        if (!editor) return;

        const doc = editor.document;

        if (doc.languageId !== "cpp") return;
        if (doc.fileName.replace(/\\/g, "/").endsWith("/template/temp.cpp")) return;

        const match = /\/\/ CURSOR[ \t]*$/m.exec(doc.getText());
        if (!match) return;

        const start = doc.positionAt(match.index);
        const end = doc.positionAt(match.index + match[0].length);

        const success = await editor.edit(edit => {
            edit.delete(new vscode.Range(start, end));
        });

        if (!success) return;

        editor.selection = new vscode.Selection(start, start);
        editor.revealRange(new vscode.Range(start, start));
    }

    // 今日のアーカイブフォルダへ移動
    async function archive() {
        const editor = vscode.window.activeTextEditor;
        if (!editor) return;

        const doc = editor.document;
        if (doc.languageId !== "cpp") return;
        if (doc.uri.scheme !== "file") return;

        const source = doc.uri;

        const relative = path.relative(ROOT, source.fsPath);
        if (relative.startsWith("..") || path.isAbsolute(relative)) {
            vscode.window.showWarningMessage("Not an AtCoder file.");
            return;
        }

        if (relative.startsWith("template/")) return;

        const now = new Date();
        const yy = String(now.getFullYear()).slice(-2);
        const mm = String(now.getMonth() + 1).padStart(2, "0");
        const dd = String(now.getDate()).padStart(2, "0");

        const directory = vscode.Uri.file(
            path.join(ROOT, "archive", `${yy}_${mm}_${dd}`)
        );

        const dest = vscode.Uri.joinPath(
            directory,
            path.basename(source.fsPath)
        );

        if (source.fsPath === dest.fsPath) return;

        if (!(await doc.save())) return;

        try {
            await vscode.workspace.fs.createDirectory(directory);

            const edit = new vscode.WorkspaceEdit();
            edit.renameFile(source, dest, { overwrite: false });

            if (await vscode.workspace.applyEdit(edit)) {
                vscode.window.setStatusBarMessage(
                    `Archived: ${path.basename(dest.fsPath)}`,
                    3000
                );
            } else {
                vscode.window.showErrorMessage("Archive failed.");
            }
        } catch (e) {
            vscode.window.showErrorMessage(`Archive failed: ${e.message}`);
        }
    }

    context.subscriptions.push(
        vscode.window.onDidChangeActiveTextEditor(moveCursor),
        vscode.commands.registerCommand("template-cursor.archive", archive)
    );

    moveCursor(vscode.window.activeTextEditor);
}

module.exports = { activate };
