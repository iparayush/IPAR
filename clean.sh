#!/usr/bin/env bash
set -e

echo "=== Cleaning IPAR Build Artifacts ==="
make clean
rm -f hello add_demo cond_demo /tmp/ipar_* /tmp/standalone_*
echo "=== Clean Complete ==="
