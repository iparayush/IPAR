#!/usr/bin/env bash
set -e

echo "=== Building IPAR Language Compiler (iparc) ==="
make clean
make -j4
echo "=== Running Test Suite ==="
make test
echo "=== Build Complete: bin/iparc ==="
