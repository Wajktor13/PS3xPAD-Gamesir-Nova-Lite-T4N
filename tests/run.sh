#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
out=$(mktemp -d)
trap 'rm -rf -- "$out"' EXIT

for test in nova series; do
    "${CC:-cc}" -std=c99 -Wall -Wextra -Werror "tests/${test}_test.c" -o "$out/$test"
    "$out/$test"
done

# These scripts extract the production callbacks and replace the PS3 APIs.
for test in usb rumble; do
    python3 "tests/${test}_mock.py" > "$out/$test.c"
    "${CC:-cc}" -std=c99 -Itests -Isrc/ps3 "$out/$test.c" -o "$out/$test"
    "$out/$test"
done
