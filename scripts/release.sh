#!/usr/bin/env bash
set -euo pipefail

VERSION="${IPAR_VERSION:-0.1.0-alpha}"
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"

OS="$(uname -s | tr '[:upper:]' '[:lower:]')"
ARCH="$(uname -m)"
PKG_NAME="ipar-${VERSION}-${OS}-${ARCH}"
DIST_DIR="${REPO_ROOT}/dist"
STAGE_DIR="${DIST_DIR}/${PKG_NAME}"
TARBALL="${DIST_DIR}/${PKG_NAME}.tar.gz"

echo "Building IPAR ${VERSION} for ${OS}/${ARCH}..."
cd "${REPO_ROOT}"
make clean
make
make test
python3 tools/run_tests.py

echo "Staging release archive in ${STAGE_DIR}..."
rm -rf "${STAGE_DIR}"
mkdir -p "${STAGE_DIR}/bin" \
         "${STAGE_DIR}/lib" \
         "${STAGE_DIR}/include/ipar" \
         "${STAGE_DIR}/share/ipar/stdlib"

cp "bin/iparc" "${STAGE_DIR}/bin/iparc"
chmod 755 "${STAGE_DIR}/bin/iparc"
cp "runtime/libipar_runtime.a" "${STAGE_DIR}/lib/libipar_runtime.a"
cp "runtime/include/ipar_runtime.h" "${STAGE_DIR}/include/ipar/ipar_runtime.h"
cp stdlib/*.ipar "${STAGE_DIR}/share/ipar/stdlib/"
cp README.md LICENSE CHANGELOG.md "${STAGE_DIR}/"

mkdir -p "${DIST_DIR}"
tar -C "${DIST_DIR}" -czf "${TARBALL}" "${PKG_NAME}"

if command -v shasum >/dev/null 2>&1; then
    (cd "${DIST_DIR}" && shasum -a 256 "${PKG_NAME}.tar.gz" > "${PKG_NAME}.tar.gz.sha256")
elif command -v sha256sum >/dev/null 2>&1; then
    (cd "${DIST_DIR}" && sha256sum "${PKG_NAME}.tar.gz" > "${PKG_NAME}.tar.gz.sha256")
fi

rm -rf "${STAGE_DIR}"
echo "Created release tarball: ${TARBALL}"
if [ -f "${TARBALL}.sha256" ]; then
    cat "${TARBALL}.sha256"
fi
