import assert from "node:assert/strict";
import fs from "node:fs";
import path from "node:path";
import vm from "node:vm";

const siteJs = fs.readFileSync(path.resolve("website/assets/site.js"), "utf8");

const windowStub = {
  matchMedia: () => ({ matches: false }),
  localStorage: { getItem: () => null, setItem: () => {} }
};

const documentStub = {
  documentElement: { setAttribute: () => {}, getAttribute: () => "dark" },
  addEventListener: () => {},
  querySelectorAll: () => [],
  getElementById: () => null
};

const ctx = { window: windowStub, document: documentStub };
ctx.window.window = ctx.window;
vm.runInNewContext(siteJs, ctx);

const highlightIpar = ctx.window.iparHighlight;
assert.equal(typeof highlightIpar, "function", "window.iparHighlight should be exported");

function decodeHtml(html) {
  return html
    .replace(/<[^>]+>/g, "")
    .replace(/&lt;/g, "<")
    .replace(/&gt;/g, ">")
    .replace(/&amp;/g, "&");
}

const sampleAllConstructs = `// line comment with numbers 123 and keywords fn let
/* multi-line
   block comment "quoted" */
import "stdlib/math.ipar";
struct Point { x: int, y: float }
const PI: float = 3.14;
fn factorial(n: int) -> int {
    let flag: bool = true;
    let ch: char = 'A';
    let label: string = "factorial(5) = 0 \\"1\\"";
    if n <= 1 && flag {
        return 1;
    } else if !false {
        for i in 0..n {
            if i == 2 { continue; }
            break;
        }
    }
    print(label);
    return n * factorial(n - 1);
}`;

const rendered = highlightIpar(sampleAllConstructs);
assert.equal(decodeHtml(rendered), sampleAllConstructs, "Highlighted text must match raw source byte-for-byte");

assert.ok(rendered.includes('<span class="tok-decl">fn</span> <span class="tok-fn">factorial</span>'));
assert.ok(rendered.includes('<span class="tok-type">int</span>'));
assert.ok(rendered.includes('<span class="tok-str">"factorial(5) = 0 \\"1\\""</span>'));
assert.ok(rendered.includes('<span class="tok-num">3.14</span>'));
assert.ok(rendered.includes('<span class="tok-com">// line comment with numbers 123 and keywords fn let</span>'));
assert.ok(rendered.includes('<span class="tok-builtin">print</span>'));
assert.ok(rendered.includes('<span class="tok-op">-&gt;</span>'));

const data = JSON.parse(fs.readFileSync(path.resolve("website/data.json"), "utf8"));
for (const ex of data.examples) {
  const html = highlightIpar(ex.code);
  assert.equal(decodeHtml(html), ex.code, `Round-trip mismatch in ${ex.file}`);
}

console.log(`Highlight unit check passed across synthetic constructs and all ${data.examples.length} repository examples.`);
