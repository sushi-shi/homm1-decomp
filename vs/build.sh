#!/usr/bin/env bash
# Run from the checkout root by the Visual Studio Makefile projects.
set -eu
program=$1
config=$2
action=$3
fix_bugs=${4:-0}

out="build/vs/$config/$program"
target=homm1
if [[ $program == editor ]]; then target=homm1_editor; fi

if [[ $action == clean ]]; then
    if [[ -f $out/build.ninja ]]; then cmake --build "$out" --target clean; fi
    exit 0
fi

# Use the Windows package's compiler, dependency paths and cross flags.
read -ra flags <<< "$cmakeFlags"
cmake -S . -B "$out" -G Ninja "${flags[@]}" -DBUILD_TESTING=OFF \
    -DCMAKE_BUILD_TYPE="${config%%-*}" -DHOMM1_LOCALE="${config#*-}" -DHOMM1_FIX_BUGS="$fix_bugs"
if [[ $action == rebuild ]]; then cmake --build "$out" --target clean; fi
cmake --build "$out" --target "$target"
