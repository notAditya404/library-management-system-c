// Takes screenshots of the real web build. Usage: node tools/screenshots.js URL
const assert = require('assert');
const { chromium } = require('playwright');
(async () => {
  const browser = await chromium.launch({ channel: 'chrome' });
  const page = await browser.newPage({ viewport: { width: 1000, height: 700 }, deviceScaleFactor: 2 });
  await page.goto(process.argv[2]);
  await page.waitForSelector('#message:has-text("Ready.")');
  const shot = async (name, expected) => {
    if (expected) assert.strictEqual(await page.textContent('#message'), expected);
    await page.screenshot({ path: `shots/${name}.png`, fullPage: true });
  };
  const add = async (id, title, author) => {
    await page.fill('#addId', id); await page.fill('#title', title); await page.fill('#author', author);
    await page.click('#addForm button');
  };
  await shot('w1_home', 'Ready.');
  await add('102', 'The Hobbit', 'J.R.R. Tolkien');
  await add('101', 'Harry Potter', 'J.K. Rowling');
  await shot('w2_add', 'Book added successfully.');
  await page.fill('#issueId', '101'); await page.fill('#student', 'Aditya'); await page.fill('#roll', '3');
  await page.click('#issueForm button');
  await shot('w3_issue', 'Book issued successfully.');
  await page.click('[data-mode="1"]');
  await shot('w4_sorted');
  await page.fill('#findId', '101');
  await page.click('#findForm button:has-text("Search")');
  await shot('w5_search', 'Book found.');
  await page.click('#deleteButton');
  await shot('w6_refused', 'Cannot delete an issued book. Return it first.');
  await page.click('[data-mode="2"]');
  await shot('w7_issued');
  await page.click('#returnButton');
  await shot('w8_return', 'Book returned successfully.');
  await page.click('#deleteButton');
  await page.click('[data-mode="0"]');
  await shot('w9_delete', 'Book deleted successfully.');
  await browser.close();
})().catch(e => { console.error(e); process.exit(1); });
