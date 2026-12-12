const vscode = require('vscode');
const path = require('node:path');
const fs = require('node:fs');
const { execFile } = require('node:child_process');
const { promisify } = require('node:util');
const execute = promisify(execFile);

async function discover(controller, suite) {
    suite.item.busy = true;
    try {
        await execute('make', ['all'], { cwd: suite.cwd });
        const { stdout } = await execute(suite.binary, ['--list'], { cwd: suite.cwd });
        const tests = stdout.trimEnd().split('\n').filter(Boolean).map(row => {
            const [name, file, line] = row.split('\t');
            const id = `${suite.item.id}/${name}`;
            const uri = vscode.Uri.file(path.resolve(suite.cwd, file));
            const test = controller.createTestItem(id, name, uri);
            const position = new vscode.Position(Number(line) - 1, 0);
            test.range = new vscode.Range(position, position);
            return test;
        });
        suite.item.children.replace(tests);
    } catch (error) {
        suite.item.error = error.stderr || error.message;
    } finally {
        suite.item.busy = false;
    }
}

function activate(context) {
    const controller = vscode.tests.createTestController('rogue-vita-tests', 'Rogue Vita');
    context.subscriptions.push(controller);
    const suites = [];

    for (const folder of vscode.workspace.workspaceFolders || []) {
        const root = folder.uri.fsPath;
        if (!fs.existsSync(path.join(root, 'dvl/tests/unit_test.h'))) continue;
        for (const [label, directory, executable] of [
            ['DVL', 'dvl/tests', 'dvl-tests'],
            ['Engine', 'tests', 'engine-tests']
        ]) {
            const cwd = path.join(root, directory);
            const item = controller.createTestItem(cwd, label);
            controller.items.add(item);
            suites.push({ cwd, binary: path.join(cwd, executable), item });
        }
    }

    controller.refreshHandler = () => Promise.all(suites.map(suite => discover(controller, suite)));
    controller.refreshHandler();

    controller.createRunProfile('Run', vscode.TestRunProfileKind.Run, async (request, token) => {
        const run = controller.createTestRun(request);
        const abort = new AbortController();
        const cancellation = token.onCancellationRequested(() => abort.abort());
        try {
            for (const suite of suites) {
                if (token.isCancellationRequested) break;
                const included = request.include;
                const runSuite = !included || included.includes(suite.item) || included.some(test => test.parent === suite.item);
                if (!runSuite || request.exclude?.includes(suite.item)) continue;

                await discover(controller, suite);
                if (suite.item.error) {
                    run.errored(suite.item, new vscode.TestMessage(suite.item.error));
                    continue;
                }

                const tests = [];
                suite.item.children.forEach(test => {
                    const selected = !included || included.includes(suite.item) || included.includes(test);
                    if (selected && !request.exclude?.includes(test)) tests.push(test);
                });

                for (const test of tests) {
                    if (token.isCancellationRequested) break;
                    run.started(test);
                    try {
                        await execute(suite.binary, ['--filter', test.label], { cwd: suite.cwd, signal: abort.signal });
                        run.passed(test);
                    } catch (error) {
                        if (token.isCancellationRequested) {
                            run.skipped(test);
                            break;
                        }
                        const detail = (error.stderr || error.message).trim();
                        const location = detail.match(/^\s*(.+?):(\d+)\s*$/m);
                        const message = new vscode.TestMessage(detail);
                        if (location) {
                            const uri = vscode.Uri.file(path.resolve(suite.cwd, location[1]));
                            message.location = new vscode.Location(uri, new vscode.Position(Number(location[2]) - 1, 0));
                        }
                        run.failed(test, message);
                    }
                }
            }
        } finally {
            cancellation.dispose();
            run.end();
        }
    }, true);
}

module.exports = { activate };
