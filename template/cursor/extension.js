const vscode = require("vscode");
const path = require("path");
const os = require("os");
const fs = require("fs/promises");

const ROOT = path.join(os.homedir(), "_ac", "_AtCoder");
const ARCHIVE = path.join(ROOT, "archive");

function formatDate(date) {
    const yy = String(date.getFullYear()).slice(-2);
    const mm = String(date.getMonth() + 1).padStart(2, "0");
    const dd = String(date.getDate()).padStart(2, "0");
    return `${yy}_${mm}_${dd}`;
}

// 指定されたディレクトリ内に収まっているか
function isInside(root, target) {
    const relative = path.relative(root, target);

    return relative !== ".." &&
        !relative.startsWith(".." + path.sep) &&
        !path.isAbsolute(relative);
}

// 相対日付をフォルダ名に変換
function resolveFolder(folder, today) {
    if (!/^[+-]\d+$/.test(folder)) return folder;

    const date = new Date(today);
    date.setDate(date.getDate() + Number(folder));

    if (!Number.isFinite(date.getTime()) ||
        date.getFullYear() < 2000 ||
        date.getFullYear() > 2099) {
        throw new Error("Invalid relative date.");
    }

    return formatDate(date);
}

// 入力から移動先を決定
function archiveDestination(input, source, today) {
    if (path.isAbsolute(input)) {
        throw new Error("Use a relative path.");
    }

    if (input.includes("\0")) {
        throw new Error("Invalid path.");
    }

    const parts = input.split("/");
    let name = parts.pop() || path.basename(source.fsPath);

    // フォルダ指定がなければ今日
    if (!parts.length) {
        parts.push(formatDate(today));
    }

    // 相対日付を変換
    const folders = parts.map(folder =>
        resolveFolder(folder, today)
    );

    if (name === "." || name === "..") {
        throw new Error("Invalid filename.");
    }

    // .cpp は省略可能
    if (!name.endsWith(".cpp")) {
        name += ".cpp";
    }

    const dest = path.resolve(ARCHIVE, ...folders, name);

    if (!isInside(ARCHIVE, dest)) {
        throw new Error("Path is outside the archive.");
    }

    return vscode.Uri.file(dest);
}

// シンボリックリンクによるarchive外への移動を防止
async function checkDestination(dest) {
    const root = await fs.realpath(ROOT);
    const archive = path.join(root, "archive");

    let current = root;

    const parts = path.relative(
        ROOT, path.dirname(dest.fsPath)
    ).split(path.sep);

    for (const part of parts) {
        current = path.join(current, part);

        try {
            const real = await fs.realpath(current);

            if (!isInside(archive, real)) {
                throw new Error("Path is outside the archive.");
            }
        } catch (e) {
            if (e.code !== "ENOENT") throw e;
        }
    }
}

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

    // アーカイブ
    async function archive(custom = false) {
        const editor = vscode.window.activeTextEditor;
        if (!editor) return;

        const doc = editor.document;

        if (doc.languageId !== "cpp") return;
        if (doc.uri.scheme !== "file") return;

        const source = doc.uri;

        if (!isInside(ROOT, source.fsPath)) {
            vscode.window.showWarningMessage("Not an AtCoder file.");
            return;
        }

        if (isInside(path.join(ROOT, "template"), source.fsPath)) {
            return;
        }

        const today = new Date();
        let input = "";

        if (custom) {
            input = await vscode.window.showInputBox({
                title: "Archive Current File",
                prompt: `Default: ${formatDate(today)}/${path.basename(source.fsPath)}`,
                placeHolder: "-1/, +2/, folder/, file, -1/file, +2/folder/file",
                validateInput: value => {
                    try {
                        archiveDestination(value, source, today);
                        return undefined;
                    } catch (e) {
                        return e.message;
                    }
                }
            });

            if (input === undefined) return;
        }

        try {
            const dest = archiveDestination(input, source, today);

            if (source.fsPath === dest.fsPath) return;

            await checkDestination(dest);

            if (!(await doc.save())) return;

            const directory = vscode.Uri.file(
                path.dirname(dest.fsPath)
            );

            await vscode.workspace.fs.createDirectory(directory);

            const edit = new vscode.WorkspaceEdit();
            edit.renameFile(source, dest, { overwrite: false });

            if (await vscode.workspace.applyEdit(edit)) {
                vscode.window.setStatusBarMessage(
                    `Archived: ${path.relative(ROOT, dest.fsPath)}`,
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
        vscode.commands.registerCommand(
            "template-cursor.archive", () => archive(false)
        ),
        vscode.commands.registerCommand(
            "template-cursor.archiveCustom", () => archive(true)
        )
    );

    moveCursor(vscode.window.activeTextEditor);
}

module.exports = { activate };
