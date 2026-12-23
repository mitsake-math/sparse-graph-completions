#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/.."
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
for name in graphs labelled; do
    "${CXX:-g++}" -O3 -Wall -Wextra -std=c++17 "checks/$name.cpp" -o "$work/$name"
    "$work/$name" >"$work/$name.csv"
    cmp "$work/$name.csv" "data/$name.csv"
done
python3 checks/verify.py >"$work/checks.txt"
cmp "$work/checks.txt" data/checks.txt
cat "$work/checks.txt"
