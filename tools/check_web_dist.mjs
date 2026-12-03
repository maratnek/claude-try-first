import fs from 'node:fs';
import path from 'node:path';

const [dist] = process.argv.slice(2);
if (!dist) {
  console.error('usage: node check_web_dist.mjs <web-dist dir>');
  process.exit(2);
}

const MAX_BYTES = 200 * 1024 * 1024;
const MAX_FILES = 1000;
const failures = [];

const files = [];
const walk = (dir) => {
  for (const e of fs.readdirSync(dir, { withFileTypes: true })) {
    const full = path.join(dir, e.name);
    if (e.isDirectory()) walk(full);
    else files.push(full);
  }
};
if (!fs.existsSync(dist) || !fs.statSync(dist).isDirectory()) {
  console.log(`FAIL: ${dist} is not a directory`);
  console.log('RESULT: FAIL');
  process.exit(1);
}
walk(dist);

let total = 0;
for (const f of files) {
  total += fs.statSync(f).size;
  const rel = path.relative(dist, f);
  if (/[ \u0000-\u001f]/.test(rel)) failures.push(`path contains a space or control character: ${rel}`);
  else if (/[^\x21-\x7e/\\]/.test(rel)) failures.push(`path contains non-ASCII characters: ${rel}`);
}

console.log(`files: ${files.length}`);
console.log(`total size: ${(total / 1024 / 1024).toFixed(2)} MB`);
if (total > MAX_BYTES) failures.push(`total size ${total} bytes exceeds ${MAX_BYTES}`);
if (files.length > MAX_FILES) failures.push(`file count ${files.length} exceeds ${MAX_FILES}`);

const htmlPath = path.join(dist, 'index.html');
if (!fs.existsSync(htmlPath)) {
  failures.push('index.html missing at dist root');
} else {
  const html = fs.readFileSync(htmlPath, 'utf8');
  if (!/<script\b[^>]*\bsrc\s*=\s*["']?(\.\/)?index\.js\b/i.test(html)) failures.push('index.html has no <script src> referencing index.js');
}

for (const name of ['index.js', 'index.wasm', 'index.data']) {
  const p = path.join(dist, name);
  if (!fs.existsSync(p)) failures.push(`${name} missing`);
  else if (fs.statSync(p).size === 0) failures.push(`${name} is empty`);
}

const wasmPath = path.join(dist, 'index.wasm');
if (fs.existsSync(wasmPath) && fs.statSync(wasmPath).size > 0) {
  const head = fs.readFileSync(wasmPath).subarray(0, 4);
  if (!head.equals(Buffer.from([0x00, 0x61, 0x73, 0x6d]))) failures.push('index.wasm does not start with magic bytes 00 61 73 6d');
}

for (const f of failures) console.log(`FAIL: ${f}`);
console.log(failures.length ? 'RESULT: FAIL' : 'RESULT: PASS');
process.exit(failures.length ? 1 : 0);
