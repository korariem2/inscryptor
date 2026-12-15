#!/usr/bin/env bash
# End-to-end checks of ./inscryptor against the seed data and CLAUDE.md.

cd "$(dirname "$0")/.." || exit 1
fails=0

expected=$(awk '/^```$/{n++; next} n==1' CLAUDE.md)
got=$(./inscryptor --print-card stoat)
if [ "$got" != "$expected" ]; then
    echo "FAIL: --print-card stoat differs from the Card display box in CLAUDE.md"
    diff <(echo "$expected") <(echo "$got")
    fails=$((fails + 1))
fi

./inscryptor --print-card no_such_card >/dev/null 2>&1
code=$?
if [ "$code" -ne 84 ]; then
    echo "FAIL: unknown card exits with $code, expected 84"
    fails=$((fails + 1))
fi

./inscryptor --bad-option >/dev/null 2>&1
code=$?
if [ "$code" -ne 84 ]; then
    echo "FAIL: bad option exits with $code, expected 84"
    fails=$((fails + 1))
fi

# A broken saves/stock.json stops the launch with 84 (in a scratch copy).
scratch=$(mktemp -d)
cp -r inscryptor data "$scratch/"
mkdir "$scratch/saves"
echo '{broken' > "$scratch/saves/stock.json"
(cd "$scratch" && ./inscryptor </dev/null >/dev/null 2>&1)
code=$?
rm -rf "$scratch"
if [ "$code" -ne 84 ]; then
    echo "FAIL: broken stock file exits with $code, expected 84"
    fails=$((fails + 1))
fi

echo "cli: $((4 - fails))/4 checks passed"
[ "$fails" -eq 0 ]
