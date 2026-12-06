const https = require('https');
const fs = require('fs');
const path = require('path');
const { spawnSync } = require('child_process');
const pkg = require('../package.json');

const OWNER_REPO = 'iparayush/IPAR';

const osName = { darwin: 'macos', linux: 'linux' }[process.platform];
const arch = { arm64: 'arm64', x64: 'x64' }[process.arch];
if (!osName || !arch) {
  console.error(`IPAR has no prebuilt binary for ${process.platform}-${process.arch} yet.`);
  process.exit(1);
}

const name = `ipar-${pkg.version}-${osName}-${arch}.tar.gz`;
const url = `https://github.com/${OWNER_REPO}/releases/download/v${pkg.version}/${name}`;
const vendor = path.join(__dirname, '..', 'vendor');
const tarball = path.join(vendor, name);

function download(u, dest, cb) {
  https.get(u, { headers: { 'User-Agent': 'ipar-installer' } }, (res) => {
    if (res.statusCode >= 300 && res.statusCode < 400 && res.headers.location) {
      res.resume();
      return download(res.headers.location, dest, cb);
    }
    if (res.statusCode !== 200) {
      return cb(new Error(`HTTP ${res.statusCode} for ${u}`));
    }
    const file = fs.createWriteStream(dest);
    res.pipe(file);
    file.on('finish', () => file.close(cb));
    file.on('error', cb);
  }).on('error', cb);
}

function extractAndFinish(archivePath, deleteAfter) {
  const r = spawnSync('tar', ['-xzf', archivePath, '-C', vendor, '--strip-components=1'], {
    stdio: 'inherit'
  });
  if (deleteAfter) {
    fs.rmSync(archivePath, { force: true });
  }
  if (r.status !== 0) {
    console.error('Extraction failed.');
    process.exit(1);
  }
  fs.chmodSync(path.join(vendor, 'bin', 'iparc'), 0o755);

  const clang = spawnSync('clang', ['--version'], { stdio: 'ignore' });
  if (clang.error || clang.status !== 0) {
    console.warn('\nNote: IPAR needs clang to build programs.');
    console.warn('macOS: xcode-select --install    Ubuntu: sudo apt install clang\n');
  }
  console.log('IPAR installed.');
}

fs.rmSync(vendor, { recursive: true, force: true });
fs.mkdirSync(vendor, { recursive: true });

const localTarball = process.env.IPAR_BINARY_TARBALL;
if (localTarball) {
  if (!fs.existsSync(localTarball)) {
    console.error(`IPAR_BINARY_TARBALL not found: ${localTarball}`);
    process.exit(1);
  }
  console.log(`Installing IPAR ${pkg.version} (${osName}-${arch}) from local tarball...`);
  extractAndFinish(localTarball, false);
} else {
  console.log(`Downloading IPAR ${pkg.version} (${osName}-${arch})...`);
  download(url, tarball, (err) => {
    if (err) {
      console.error('Download failed:', err.message);
      process.exit(1);
    }
    extractAndFinish(tarball, true);
  });
}
