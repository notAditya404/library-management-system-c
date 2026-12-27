// Runs the compiled WebAssembly module in Node and checks the operations.
const assert = require('assert');
const createLibrary = require('../site/library.js');

createLibrary().then(lib => {
  const call = (name, types = [], args = []) => lib.ccall(name, 'number', types, args);
  const add = (id, t, a) => call('lib_add', ['number', 'string', 'string'], [id, t, a]);
  const issue = (id, s, r) => call('lib_issue', ['number', 'string', 'number'], [id, s, r]);
  const list = mode => JSON.parse(lib.ccall('lib_list', 'string', ['number'], [mode]));
  const ids = mode => list(mode).map(b => b.id);

  call('lib_init');
  for (const id of [50, 30, 70, 20, 40]) assert.strictEqual(add(id, 'Book "' + id + '"', 'A\\B'), 0);
  assert.strictEqual(add(50, 'x', 'y'), 2);
  assert.strictEqual(add(0, 'x', 'y'), 1);
  assert.deepStrictEqual(ids(0), [50, 30, 70, 20, 40]);
  assert.deepStrictEqual(ids(1), [20, 30, 40, 50, 70]);
  assert.strictEqual(issue(30, 'Aditya', 3), 0);
  assert.strictEqual(issue(30, 'Aditya', 3), 4);
  assert.strictEqual(call('lib_delete', ['number'], [30]), 6);

  assert.strictEqual(call('lib_save'), 1);
  call('lib_init');                               // reload from books.txt
  assert.deepStrictEqual(ids(2), [30]);
  assert.strictEqual(list(2)[0].student, 'Aditya');
  assert.strictEqual(list(2)[0].title, 'Book "30"');

  assert.strictEqual(call('lib_return', ['number'], [30]), 0);
  assert.strictEqual(call('lib_return', ['number'], [30]), 5);
  assert.strictEqual(call('lib_delete', ['number'], [30]), 0);
  assert.strictEqual(call('lib_delete', ['number'], [30]), 3);
  assert.deepStrictEqual(ids(1), [20, 40, 50, 70]);
  console.log('Web module test passed.');
}).catch(e => { console.error(e); process.exit(1); });
