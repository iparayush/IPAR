#!/usr/bin/env bash
set -e

echo "=== Installing IPAR Language Compiler (iparc) ==="

PREFIX="${PREFIX:-$HOME/.local}"

make install PREFIX="$PREFIX"

echo ""
echo "=== Verification ==="
"$PREFIX/bin/iparc" version
echo ""
echo "Successfully installed 'iparc' to $PREFIX/bin/iparc!"
echo "Ensure '$PREFIX/bin' is in your PATH (e.g. in ~/.zshrc):"
echo "  export PATH=\"$PREFIX/bin:\$PATH\""
