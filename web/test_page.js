// Opens the built page in a real browser and uses it like a user.
// Usage: node web/test_page.js http://localhost:8000
const assert = require('assert');
const { chromium } = require('playwright');

(async () => {
  const browser = await chromium.launch(process.env.CHANNEL ? { channel: process.env.CHANNEL } : {});
  const page = await browser.newPage();
  const errors = [];
  page.on('pageerror', e => errors.push(e.message));
  const message = () => page.textContent('#message');

  await page.goto(process.argv[2]);
  await page.waitForSelector('#message:has-text("Ready.")');
  await page.fill('#addId', '101');
  await page.fill('#title', 'Harry Potter');
  await page.fill('#author', 'J.K. Rowling');
  await page.click('#addForm button');
  assert.strictEqual(await message(), 'Book added successfully.');
  await page.fill('#issueId', '101');
  await page.fill('#student', 'Aditya');
  await page.fill('#roll', '3');
  await page.click('#issueForm button');
  assert.strictEqual(await message(), 'Book issued successfully.');

  await page.reload();                                   // records must survive
  await page.waitForSelector('#message:has-text("Ready.")');
  assert.match(await page.textContent('#rows'), /Harry Potter.*Issued.*Aditya/);

  await page.fill('#findId', '101');
  await page.click('#deleteButton');
  assert.match(await message(), /Cannot delete an issued book/);
  await page.click('#returnButton');
  await page.click('#deleteButton');
  assert.strictEqual(await message(), 'Book deleted successfully.');
  assert.strictEqual(await page.textContent('#rows'), '');
  assert.deepStrictEqual(errors, []);
  await browser.close();
  console.log('Page test passed.');
})().catch(e => { console.error(e); process.exit(1); });
