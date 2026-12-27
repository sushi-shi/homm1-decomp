#!/usr/bin/env bash
# Run from the checkout root by the Visual Studio Makefile projects.
set -eu
program=$1
config=$2
action=$3
fix_bugs=--no-fix-bugs
if [[ ${4:-0} == 1 ]]; then fix_bugs=--fix-bugs; fi

out="build/vs/$config"
exe=HEROES.EXE
if [[ $program == editor ]]; then exe=EDITOR.EXE; fi
if [[ $action == clean ]]; then
    rm -f "$out/$exe"
    exit 0
fi

# Each build compiles the entire target. Keep the Wine prefix and
# temporary objects on Linux even when the checkout is on Windows.
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
python3 build.py --target "$program" --locale "$config" --out "$work" "$fix_bugs"
mkdir -p "$out"
cp "$work/$config/$exe" "$out/"
