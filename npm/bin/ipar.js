#!/usr/bin/env node
const { spawnSync } = require('child_process');
const path = require('path');
const fs = require('fs');

const exe = path.join(__dirname, '..', 'vendor', 'bin', 'iparc');
if (!fs.existsSync(exe)) {
  console.error('The iparc binary is missing. Reinstall with: npm rebuild ipar-lang');
  process.exit(1);
}
const r = spawnSync(exe, process.argv.slice(2), { stdio: 'inherit' });
if (r.error) {
  console.error(r.error.message);
  process.exit(1);
}
process.exit(r.status === null ? 1 : r.status);
